# Efficient One-Way Private Set Union Secure Against Malicious Senders from Symmetric-Key Techniques

## Build

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --target onemalpsu_sender onemalpsu_receiver --parallel
```

## Run the experiments

```bash
./run_paper_experiments.sh --runs 3
```

Build before running:

```bash
./run_paper_experiments.sh --runs 3 --build
```

List the experiment matrix without running it:

```bash
./run_paper_experiments.sh --dry-run --runs 3
```

Use a persistent output directory for resumable execution:

```bash
./run_paper_experiments.sh --runs 3 --output-dir results/paper_rerun
```

Run the same command again after an interruption to continue from the last
completed point.
