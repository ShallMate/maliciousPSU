# Efficient One-Way Private Set Union Secure Against Malicious Senders from Symmetric-Key Techniques

## Build

Run the commands below from the repository root in Bash. The build and experiments were tested on Ubuntu 24.04 with GCC 13, CMake 3.28, an Intel Core i7-1165G7 and 16 GB of RAM. The default build uses AVX-512, AVX2, AES-NI, BMI2 and PCLMUL. CMake downloads the third-party libraries during configuration.

```bash
sudo apt-get update
sudo apt-get install -y build-essential cmake ninja-build git ca-certificates patch \
  autoconf automake libtool iproute2 util-linux
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release -DPARALLEL_FETCH=4
cmake --build build --target onemalpsu_sender onemalpsu_receiver --parallel 4
```

## Run the experiments

The script runs both parties on the same machine with one thread per party. Keep the defaults for Silent OT, the 32,768-item batches and the released implementation's 64-bit equality tags.

To check the build, run the four Table 2 configurations once at set size 4,096. A successful run reports `failures=0` and writes four data rows to `results/smoke/table2.csv`. Each receiver summary in `results/smoke/logs/` must report `union_size=7492`.

```bash
./run_paper_experiments.sh --groups table2 --sizes 12 --profiles lan \
  --network-mode none --runs 1 --output-dir results/smoke
```

To reproduce all tables and Figure 15 for the protocols in this repository, run the full matrix. The first command lists the 210 measurement points. The second runs three trials per point, for 630 two-party executions. WAN emulation requires Linux user and network namespaces and `tc netem`.

```bash
./run_paper_experiments.sh --dry-run --runs 3
./run_paper_experiments.sh --runs 3 --output-dir results/paper
```

To resume an interrupted run, repeat its command with the same output directory. The script skips completed points. Use a fresh directory when changing the build, backend or trial count.

## Read the results

Each CSV row represents one configuration. Match `variant`, `okvs`, `log_n` and `network` to the paper. For Figure 15, use `sweep` and `sweep_value` to identify the network setting.

| Output file | Paper reference |
| --- | --- |
| `table2.csv` | Table 2, malicious-sender PSU (Figures 13 and 14) |
| `table3.csv` | Table 3, semi-honest PSU (Figure 17, labeled `Figure19` in the CSV) |
| `table4.csv` through `table7.csv` | Tables 4–7, PSI-CA, PSI, Card-sum and Card-secret-sharing, respectively |
| `table8.csv` | Table 8, EMQRPMT and ESSMQRPMT |
| `figure15.csv` | Figure 15, RTT, bandwidth and packet-loss sweeps |

`time_s` is the median over trials of the slower party's protocol time. For `communication_mb`, the script takes the larger of the two parties' reported totals in each trial, then takes the median. Compare the LAN rows directly with the paper's MB values. The artifact divides byte counts by 2²⁰.

Small differences in median running times and derived speedups are expected because timing depends on CPU speed, system load and network emulation. Occasional small differences in the reported MB totals are also normal for matching configurations. If a difference is large or appears systematically across configurations, check the commit, hardware and run settings in `environment.txt` and both parties' output in `logs/`.
