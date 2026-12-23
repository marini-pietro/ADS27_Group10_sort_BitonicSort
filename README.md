# README

University group project about algorithmic and historical analysis of the Bitonic sorting algorithm.  
Class: Algorithms and Data Structures - Module 1, 2026

## Reproducibility commands

See `implementation\utility_scripts`, `implementation\tests\run.sh` and `implementation\benchmarking\run.sh`.

Pietro Marini: the toolchain I've used for this project doesn't seem to contain the -fsanitize=address flag (linker cannot find the AddressSanitizer runtime library `libasan`), so I've also added the Linux script I used to build the project in a Ubuntu instance in WSL.  

Michele Riolfi: primarly worked inside of a Ubuntu instance in Github Codespaces, see `implementation\benchmarking\benchmark_machine_specs.txt` for more details.

## Effort division

| Task | Responsible | Additional notes | Completion status |
| ----- | ----------- | --------------- | ----------------- |
| Historical paper and sources | Pietro Marini |  | Completed |
| Historical context, notes, and details | Javidan Tahmazli | Pietro Marini for checking, revising and formatting | Completed |
| Algorithm reconstruction and pseudocode | Pietro Marini |  | Completed |
| Implementation | Pietro Marini |  | Completed |
| Correctness and testing | Michele Riolfi |  | Completed |
| Complexity and performance analysis | Michele Riolfi |  | Completed |
| Experimental evaluation | Michele Riolfi |  | Completed |
| Reality check, evolution, and legacy | Everyone | Michele Riolfi for the research,  Javidan Tahmazli for the writing and Pietro Marini for revising and formatting | Michele Riolfi completed |
| Documentation and reproducibility | Pietro Marini | Test and benchmark scripts done by Michele Riolfi | Completed |
| Final checks, tools, tidyness and code explanations | Pietro Marini |  | Completed |

Some LaTeX related commits may appear under Pietro Marini, even when someone else did the work.  
This is because Pietro Marini owns both the repository and the Overleaf project, and commits made through Overleaf’s GitHub integration are attributed to the project owner. See the table above for who did the actual work.