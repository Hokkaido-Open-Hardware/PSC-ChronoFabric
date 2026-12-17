fn pipelined_sweep(circuit: &mut Circuit, states: &mut [Tile; TILES],
                   drive: [u32; 2], prev: u32, digest: &mut SweepDigest) {
    let first = states[0];
    circuit.set_inputs(tile_inputs(first, prev, drive));
    circuit.start_eval();
    let mut prev = first[TILE_WORDS - 1] >> 31;

    for index in 1..TILES {
        let old = states[index];
        let next_inputs = tile_inputs(old, prev, drive);
        // Collect the result before reusing the PLE input and output registers.
        let previous_result = circuit.read_eval_outputs();
        circuit.set_inputs(next_inputs);
        circuit.start_eval();
        // Commit the previous tile while the PLE evaluates the next one.
        let updated = pack_outputs(previous_result);
        states[index - 1] = updated;
        if VERIFY_IN_WINDOW {
            digest.record_words(&updated);
        }
        prev = old[TILE_WORDS - 1] >> 31;
    }

    let updated = pack_outputs(circuit.read_eval_outputs());
    states[TILES - 1] = updated;
    if VERIFY_IN_WINDOW {
        digest.record_last_tile(&updated);
    }
}
