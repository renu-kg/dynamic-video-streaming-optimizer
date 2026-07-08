# Contributing to this Project

First off, thank you for considering contributing to this repository! We welcome contributions to improve algorithms, add features, and fix issues.

## How Can I Contribute?

### Reporting Bugs
- Use the GitHub Issue Tracker to report bugs.
- Include details about your environment, sample input that caused the bug, and the expected vs. actual output.

### Proposing Enhancements
- Open a new issue detailing the feature you'd like to see, why it is useful, and how it fits into the project's logic.

### Pull Requests
1. Fork the repository.
2. Create a new branch for your feature (`git checkout -b feature/amazing-feature`).
3. Implement your changes, keeping coding style clean and consistent.
4. Add comments and documentation where appropriate.
5. Verify the code compiles cleanly using the `Makefile` with zero warnings:
   ```bash
   make compile
   ```
6. Commit your changes (`git commit -m 'Add amazing feature'`).
7. Push to the branch (`git push origin feature/amazing-feature`).
8. Create a new Pull Request.

## Code Style Guidelines
- Format source code with standard C99 indentation.
- Always validate user input to prevent menu hangs.
- Ensure all floating-point comparisons use epsilon checks (`fabs(val) < 1e-9`).
- Declare helper functions as static if they are only used locally.
