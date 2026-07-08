# Dynamic Video Streaming Optimizer

[![Language](https://img.shields.io/badge/Language-C-blue.svg)](https://en.wikipedia.org/wiki/C_(programming_language))
[![License: MIT](https://img.shields.io/badge/License-MIT-yellow.svg)](#license)
[![Build](https://img.shields.io/badge/Build-Makefile-orange.svg)](#compilation-and-execution)
[![Cohort](https://img.shields.io/badge/Cohort-TOP%204.0-brightgreen.svg)](https://github.com/RenuKG)

A lightweight simulation tool that models **Dynamic Adaptive Streaming over HTTP (DASH)**. This optimizer simulates real-time network fluctuations and performs dynamic bitrate adjustments using a **Greedy Selection** algorithm. It optimizes user experiences (QoE) by maximizing resolution quality while preserving buffer safety.

Developed as part of the **Technology Orientation Program 4.0 (TOP 4.0)**, supported by the **Vidyaposhak Scholarship Program**.

---

## 📖 Table of Contents
- [Project Overview](#project-overview)
- [Key Features](#key-features)
- [System Architecture & Algorithm Logic](#system-architecture--algorithm-logic)
- [Big-O Complexity Analysis](#big-o-complexity-analysis)
- [Repository Structure](#repository-structure)
- [Compilation and Execution](#compilation-and-execution)
- [Sample Execution Flow](#sample-execution-flow)
- [Code Optimization & Bug Fixes](#code-optimization--bug-fixes)
- [Future Enhancements & Learning Outcomes](#future-enhancements--learning-outcomes)
- [License](#license)
- [Author](#author)

---

## 🌟 Project Overview
Video streaming accounts for a massive share of global web traffic. Under volatile network connections, modern video players dynamically switch between different video resolutions (e.g., 360p, 720p, 1080p, 4K) to prevent video stalling. This optimizer models a dynamic client engine that reads network bandwidth and buffer length, selecting the highest possible video bitrate that is less than or equal to the available bandwidth.

---

## ⚡ Key Features
- **Greedy Bitrate Selection**: Instantly resolves the optimal streaming profile by evaluating available bandwidth options.
- **Buffer & Network Health Diagnostics**: Real-time evaluation of streaming conditions (categorized from "Poor" to "Excellent").
- **Robust CLI Input Protection**: Implements loops validating `scanf` returns, checking bounds dynamically, and flushing input buffers to avoid infinite loops on invalid input.
- **Floating-Point Math Safety**: Calculates average bandwidth as double precision, utilizing epsilon comparison (`fabs(averageBandwidth) < 1e-9`) for safer floating-point representation.
- **Integer Overflow Protection**: Incorporates standard boundaries check from `<limits.h>` (`INT_MAX`) to prevent memory/accumulation anomalies.

---

## ⚙️ System Architecture & Algorithm Logic
The system stores pre-configured profiles mapping video resolutions to bitrates:
- **240p**: 300 Kbps
- **360p**: 700 Kbps
- **480p**: 1500 Kbps
- **720p**: 3000 Kbps
- **1080p**: 6000 Kbps
- **4K**: 15000 Kbps

### Bitrate Selection Loop:
For each bandwidth reading:
1. Scan the list of quality profiles.
2. Select the highest profile where `bitrate <= bandwidth`.
3. If no profile satisfies the condition, the engine defaults to the lowest available quality profile (240p) to avoid complete starvation.
4. Accumulate the bandwidth readings to compute the average bandwidth and output a summary status report.

```
       +---------------------------------------------+
       |             User Inputs                     |
       |     (Buffer Size, Number of Readings)       |
       +---------------------------------------------+
                              |
                              v
                 For each Bandwidth Reading
                              |
                              v
       +---------------------------------------------+
       | Select highest quality where                |
       | qualities[i].bitrate <= current_bandwidth   |
       +---------------------------------------------+
                              |
                              v
                 Are all readings processed?
                         /        \
                       No         Yes
                       /            \
                      v              v
         [Process Next Reading]    +------------------------------+
                                   | 1. Compute average bandwidth |
                                   | 2. Display final resolution  |
                                   | 3. Output buffer & network   |
                                   |    health diagnostics        |
                                   +------------------------------+
```

---

## 📊 Big-O Complexity Analysis
- **Time Complexity**:
  - **Single Quality Selection**: $O(Q)$ where $Q$ is the number of quality profiles. Since $Q = 6$ (constant), this operation is $O(1)$.
  - **Bandwidth Readings Iteration**: $O(R \cdot Q)$ where $R$ is the number of bandwidth readings. With a constant $Q$, this evaluates to $O(R)$ time.
  - **Overall Time Complexity**: $O(R)$ where $R$ is the number of bandwidth readings.
- **Space Complexity**: $O(1)$ auxiliary space, since we do not store individual readings in memory and process them on the fly.

---

## 📂 Repository Structure
```
.
├── LICENSE
├── Makefile
├── CONTRIBUTING.md
├── CODE_OF_CONDUCT.md
├── CHANGELOG.md
├── README.md
├── docs/
│   ├── Project2-visa.pdf
│   ├── opti_mail.pdf
│   └── screenshots/
│       ├── Screenshot 2026-06-07 112125.png
│       ├── Screenshot 2026-06-07 112159.png
│       └── Screenshot 2026-06-07 112228.png
└── src/
    └── main.c
```

---

## 🛠️ Compilation and Execution

### Prerequisites
- GCC Compiler (or any compatible C99 compiler).
- GNU Make.

### Command Line Instructions
1. **Compile the Project**:
   ```bash
   make compile
   ```
   This generates a binary called `streaming_optimizer` (or `streaming_optimizer.exe` on Windows) in the root folder.

2. **Run the Binary**:
   - **Linux/macOS**:
     ```bash
     ./streaming_optimizer
     ```
   - **Windows (CMD/PowerShell)**:
     ```powershell
     .\streaming_optimizer.exe
     ```

3. **Clean Build Artifacts**:
   ```bash
   make clean
   ```

---

## 🖥️ Sample Execution Flow

```text
Enter buffer size (seconds): 15
Enter number of bandwidth readings: 4

========== STREAMING OPTIMIZATION ==========

Enter bandwidth reading 1 (Kbps): 8000
Bandwidth       : 8000 Kbps
Selected Quality: 1080p
Bitrate         : 6000 Kbps

Enter bandwidth reading 2 (Kbps): 5000
Bandwidth       : 5000 Kbps
Selected Quality: 720p
Bitrate         : 3000 Kbps

Enter bandwidth reading 3 (Kbps): 2000
Bandwidth       : 2000 Kbps
Selected Quality: 480p
Bitrate         : 1500 Kbps

Enter bandwidth reading 4 (Kbps): 12000
Bandwidth       : 12000 Kbps
Selected Quality: 1080p
Bitrate         : 6000 Kbps

========== FINAL STREAMING REPORT ==========
Average Bandwidth : 6750.00 Kbps
Selected Quality  : 1080p
Required Bitrate  : 6000 Kbps
Buffer Health     : Good
Network Status    : Good

========== OPTIMIZATION RESULT ==========
Adaptive bitrate selection completed successfully.
Video quality optimized according to bandwidth conditions.
Streaming performance monitored using bandwidth and buffer analysis.
```

---

## 🔧 Code Optimization & Bug Fixes
The original codebase was updated to meet enterprise standards:
- **Flushed Input Buffers**: Handled menu/loop hangs by checking the return value of `scanf` and using `clearInputBuffer()` to clean invalid inputs.
- **Epsilon Bound Checks**: Refactored the average bandwidth variable to double precision and implemented a math epsilon check (`fabs(averageBandwidth) < 1e-9`) using `<math.h>`.
- **Overflow Avoidance**: Incorporated dynamic overflow checks using `<limits.h>` constants like `INT_MAX` before adding to the cumulative total.

---

## 🧠 Future Enhancements & Learning Outcomes
### Future Enhancements
- **Dynamic Buffer Simulation**: Add depletion calculations to model rebuffering events realistically.
- **Heuristic Quality Switching**: Implement algorithms that minimize rapid quality switches to improve visual comfort.
- **Multi-Client Simulation**: Run concurrent client instances to check network sharing logic.

### Learning Outcomes
- Modeling dynamic client-side logic using structured types in C.
- Applying greedy algorithms to real-time resource allocation.
- Developing robust CLI input validations in C.

---

## 📄 License
This project is licensed under the MIT License - see the [LICENSE](LICENSE) file for details.

---

## 👤 Author
**Renu K G**  
*Student at Bapuji Institute of Engineering and Technology, Davanagere*  
*TOP 4.0 Scholar supported by Vidyaposhak Scholarship Program*
