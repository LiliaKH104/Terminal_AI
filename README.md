
# 🤖 Terminal AI

**Your AI buddy, right inside the terminal!**

Tired of switching tabs to ask AI questions? Just open your terminal and chat!

Terminal AI is a simple command-line AI assistant written in C.

It was originally built to use the **Mistral AI API**, but since its API required a paid subscription, I switched to **Groq** to keep things free (within its usage limits).

## ✨ Features

- 💬 Chat with AI directly from your terminal.
- 🌐 Send HTTP/HTTPS requests.
- 📦 Handle JSON responses.
- 🔐 Secure API key authentication.
- ⚡ Lightweight C implementation.

## 🛠️ Built With

- C
- libcurl
- cJSON
- Groq API
- GCC & Make

## 📦 Installation

Install the dependencies:

```bash
sudo apt install gcc make libcurl4-openssl-dev libcjson-dev
```

Set up your [Groq API key](https://console.groq.com/):

```bash
export GROQ_API_KEY="your_api_key"
```

Build and run:

```bash
make
./terminal-ai
```

## 🌍 Networking Under the Hood

This little chatbot is also a networking project!

It demonstrates:
- HTTP and HTTPS
- TCP communication
- DNS resolution
- JSON data exchange
- API authentication

libcurl takes care of the low-level networking details.

