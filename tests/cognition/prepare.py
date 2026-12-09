#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""Convert the external E2 descriptor in scratch and generate a seeded host oracle."""
import argparse
import ctypes as ct
import hashlib
import importlib
import json
from pathlib import Path
import struct
import subprocess
import sys


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("inference", type=Path)
    parser.add_argument("pestinha", type=Path)
    parser.add_argument("scratch", type=Path)
    args = parser.parse_args()
    inf, pet, out = (p.resolve() for p in (args.inference, args.pestinha, args.scratch))
    revision = subprocess.check_output(["git", "-C", str(pet), "rev-parse", "HEAD"], text=True).strip()
    if revision != "9274909ddfdf8d7312c52a1692f443978f346407":
        parser.error("use the pinned JJDSNT Pestinha reference revision")
    if subprocess.check_output(["git", "-C", str(pet), "status", "--porcelain", "--", "pestinha"], text=True):
        parser.error("use a clean external reference checkout")
    sys.path[:0] = [str(inf / "tests/e2"), str(pet)]
    from pestinha_host import CORE_DIGEST, PLAN, F64, Model, View, as_model, load_api

    if hashlib.sha256((pet / "pestinha/core/nervous_system.py").read_bytes()).hexdigest() != CORE_DIGEST:
        parser.error("external neural core digest differs from E2")
    module = importlib.import_module("pestinha.core.nervous_system")
    brain = module.LIFBrain(seed=7)
    model, descriptor_bytes = as_model(brain, module)
    nodes = model.sensors + model.neurons
    data = bytearray(b"LIFM\x01\0\0\0")
    counts = (model.sensors, model.neurons, model.channels, model.pools, model.slots, model.edge_count)
    data += struct.pack("<7I6d", *counts, model.refractory_ticks, model.sigma, model.trace_decay,
                        model.read_tau, model.eligibility_tau, model.minimum, model.maximum)
    for i in range(model.sensors):
        item = model.sensor[i]
        data += struct.pack("<I3d", item.channel, item.probability, item.depression, item.recovery)
    for i in range(model.neurons):
        item = model.neuron[i]
        data += struct.pack("<3d", item.leak, item.adapt_decay, item.adapt_increment)
    data += struct.pack(f"<{nodes + 1}I", *model.offset[:nodes+1])
    for i in range(model.edge_count):
        item = model.edge[i]
        data += struct.pack("<2I2d", item.target, item.slot, item.base, item.modulation)
    for i in range(model.slots):
        item = model.plastic[i]
        data += struct.pack("<Id", item.channel, item.sign)
    data += struct.pack(f"<{nodes + model.pools}I", *model.pool[:nodes], *model.pool_size[:model.pools])
    out.mkdir(exist_ok=True)
    (out / "pestinha.lif").write_bytes(data)
    host = out / "lif-host.so"
    subprocess.run(["cc", "-std=c11", "-O2", "-ffp-contract=off", "-shared", "-fPIC",
                    str(inf / "src/snn/lif.c"), "-lm", "-o", str(host)], check=True)
    lib = load_api(host)
    session = ct.c_void_p()
    if lib.lif_create(ct.byref(model), 7, ct.byref(session)):
        raise ValueError("E2 descriptor rejected by host engine")
    expected = []
    view = View()
    try:
        with (out / "plan.txt").open("w") as plan:
            for inputs, ticks, reward in PLAN:
                values = tuple(inputs.get(name, 0) for name in brain.sensory_names)
                levels = (F64 * model.channels)(*values)
                print(ticks, reward, *values, file=plan)
                assert lib.lif_set_input(session, levels, model.channels) == 0
                for _ in range(ticks):
                    assert lib.lif_tick(session, None, None) == 0
                assert lib.lif_publish_rates(session) == 0
                assert lib.lif_reward(session, reward, ticks * .001, .5) == 0
                lib.lif_view(session, ct.byref(view))
                expected.append(list(view.rates[:model.pools]))
        (out / "expected.json").write_text(json.dumps(expected) + "\n")
        print(json.dumps(dict(nodes=nodes, sensory_cells=model.sensors, lif_cells=model.neurons,
                              channels=model.channels, pools=model.pools, edges=model.edge_count,
                              base_edges=sum(model.edge[i].base != 0 for i in range(model.edge_count)),
                              descriptor_bytes=descriptor_bytes, artifact_bytes=len(data),
                              artifact_sha256=hashlib.sha256(data).hexdigest(),
                              host_session_bytes=lib.lif_session_bytes(session)), indent=2))
    finally:
        lib.lif_destroy(session)


if __name__ == "__main__":
    main()
