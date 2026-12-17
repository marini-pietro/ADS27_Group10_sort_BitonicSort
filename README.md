# README

University group project about algorithmic and historical analysis of the Bitonic sorting algorithm.  
Class: Algorithms and Data Structures - Module 1, 2026

## Reproducibility commands

See `implementation\utility_scripts`.  

Pietro Marini: the toolchain I've used for this project doesn't seem to contain the -fsanitize=address flag (linker cannot find the AddressSanitizer runtime library `libasan`), so I've also added the Linux script I used to build the project in a Ubuntu instance in WSL.  

This section needs to be fleshed out further this is just a placeholder for now.

## Effort division

| Task | Responsible | Additional notes |
| ----- | ----------- | --------------- |
| Historical paper and sources | Pietro Marini | Javidan Tahmazli for checking and revising
| Historical context, notes, and curiosities | Javidan Tahmazli |  |
| Algorithm reconstruction and pseudocode | Javidan Tahmazli and Pietro Marini |  |
| Implementation | Pietro Marini |  |
| Correctness and testing | Michele Riolfi |  |
| Complexity and performance analysis | Michele Riolfi |  |
| Experimental evaluation | Michele Riolfi |  |
| Reality check, evolution, and legacy | Michele Riolfi |  |
| Documentation and reproducibility | Javidan Tahmazli |  |
| Final check and tidyness | Pietro Marini |  |

Some Latex related commits may appear to be done by Pietro Marini even if the actual work is done by someone else.  
This is just because Pietro Marini is both the owner of the repository and of the Overleaf project, for the actual work divions refer to the table above.