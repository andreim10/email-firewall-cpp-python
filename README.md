# Intelligent Email Firewall (C++ & Python Hybrid Architecture)

An advanced, two-tier firewall system designed to intercept, filter, and classify raw text stream messages using high-performance string matching in C++ and Machine Learning text classification in Python via TCP/IP sockets.

## 🚀 System Architecture

The project employs a hybrid development approach to leverage the core strengths of both languages:
1. **Low-Level Ingestion & Pre-Filtering (C++)**: Handles rapid data ingestion, low-level regex filtering (blocking known exploit patterns and malicious URLs), and connection management using asynchronous communication constructs.
2. **AI-Driven Processing Layer (Python)**: Receives the pre-filtered clean text streams over local TCP network sockets and applies a probabilistic NLP model to make context-aware safety decisions
## 🛠️ Features

- **Regex Performance Layer**: Instantly drops malformed messages or explicit network security threats in C++17 before wasting AI inference cycles.
- **IPC Network Backbone**: Full socket implementation bridging native C++ compiler structures with interpreted Python scripting via standard TCP loopback (`127.0.0.1:8080`).
- **Probabilistic NLP Classifier**: Integrates a `MultinomialNB` model trained live on the standard *SMS Spam Collection* dataset, achieving highly accurate confidence scores for internal inbox sorting.

## 📦 Prerequisites

Before building, ensure you have the following components installed on your environment:
- **Windows Environment**: A working GCC/G++ installation via MSYS2 (supporting C++17 standard).
- **Network Driver**: WinSock2 development libraries (`lws2_32`) mapped in the environment path.
- **Python Framework**: Python 3.x with the `scikit-learn` module.

```bash
pip install scikit-learn
   
