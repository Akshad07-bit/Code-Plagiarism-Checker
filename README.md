# Code Plagiarism Checker

A C/C++ source code similarity checker that detects copied
assignments even when variable names are changed, code is
reordered, or comments are added.

## Goal
Compare two or more C/C++ files and report a similarity score
with the matching code highlighted.

## Planned approach
1. Tokenize the code
2. Normalize (replace names and numbers with generic tokens)
3. Break into k-grams and hash them
4. Select fingerprints (winnowing)
5. Compare fingerprints and calculate similarity

## Status
- [ ] Test dataset
- [ ] Tokenizer
- [ ] Normalization
- [ ] k-gram hashing
- [ ] Similarity score
- [ ] Web interface

## Tech
C++ (core engine), HTML/CSS/JS (interface, later)
