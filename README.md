# Large-Scale Genomic Repeat Discovery in Human Chromosome Y

## 📌 Overview

This project implements a **scalable genomic analysis pipeline** to identify the **longest repeating DNA sequences** in large-scale genomic data, specifically **human chromosome Y (~62 million bases)**.

The solution leverages advanced string-processing techniques such as **suffix arrays** and **Longest Common Prefix (LCP)** arrays to efficiently detect repeated substrings in linear or near-linear time.

---

## 🚀 Key Features

* 🧬 Detects **longest repeating substrings** in genomic sequences
* ⚡ Efficient construction using **suffix arrays (libdivsufsort)**
* 🧠 Custom implementation of **linear-time LCP algorithm**
* 📊 Performance benchmarking across multiple pipeline stages
* 🔍 Comparative analysis on **real vs synthetic DNA sequences**

---

## 🏗️ Methodology

### 1. Suffix Array Construction

* Built using **libdivsufsort**
* Provides sorted order of all suffixes in the DNA sequence

### 2. LCP Array Construction

* Implemented from scratch (linear-time algorithm)
* Computes longest common prefixes between adjacent suffixes

### 3. Longest Repeat Detection

* Maximum value in LCP array → length of longest repeat
* Corresponding suffix indices → starting positions

---

## ⚙️ Tech Stack

* **Language:** C++
* **Library:** libdivsufsort
* **Concepts:**

  * Suffix Arrays
  * LCP Arrays
  * String Algorithms
  * Genomic Data Processing

---

## 📊 Performance Evaluation

Benchmarked across key stages:

* Suffix Array Construction
* LCP Array Computation
* Repeat Extraction

Metrics analyzed:

* Runtime scalability
* Performance on large datasets (~62M bases)

---

## 📁 Dataset

* **Human Chromosome Y (~62M bases)**
* Source: NCBI Genome Database

---

## ▶️ How to Run

### 1. Clone the repository

```bash
git clone <your-repo-link>
cd <repo-name>
```

### 2. Install dependencies

* Install **libdivsufsort**

### 3. Compile

```bash
g++ -O3 main.cpp -ldivsufsort -o repeat_finder
```

### 4. Run

```bash
./repeat_finder
```

---

## 📌 Results Summary

* Efficient identification of longest repeats in large genomic sequences
* Demonstrates scalability of suffix array–based approaches
* Highlights differences between structured genomic data and random DNA

---

## 🔗 References

* FASTA Format: https://en.wikipedia.org/wiki/FASTA_format
* libdivsufsort: https://github.com/y-256/libdivsufsort

---

## 👤 Author

**Satyajeet Kumar**
M.Tech Computational and Data Sciences, IISc

---

## ⭐ Future Work

* Parallel suffix array construction
* Memory-optimized implementations
* Integration with genome annotation pipelines

---
