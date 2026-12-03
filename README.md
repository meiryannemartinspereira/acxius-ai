# Acxius AI

**An independent AI integration and agent ecosystem built in C++.**

Acxius AI is an open-source project focused on building a modular infrastructure for AI model integration, agent orchestration, and tool execution.

The project aims to provide a simple and extensible way for AI agents to interact with internal and external services through well-defined interfaces.

Acxius AI is designed to operate independently while remaining compatible with the broader Acxius ecosystem.

## Project Vision

Acxius AI aims to provide an independent foundation for building AI-powered applications and agents.

Its main responsibilities include:

- AI model integration.
- Agent creation and orchestration.
- Tool registration and execution.
- HTTP communication with internal and external services.
- API integration.
- Code generation and execution workflows.
- Communication with other Acxius components.

The project prioritizes modularity, simplicity, and clear separation of responsibilities.

## Architecture

Acxius AI follows a modular architecture in which agents interact with models and tools to perform operations.

```text
AcxiusModel
     |
     v
   Agent
     |
     v
   Tools
     |
     v
 HTTP Client
     |
     v
 Services / External APIs
     |
     v
  Repositories
```

### Core Components

| Component | Responsibility |
|---|---|
| Model | Provides integration with AI models. |
| Agent | Coordinates model interaction and tool usage. |
| Tools | Defines the operations available to agents. |
| HTTP Client | Handles communication with HTTP services and APIs. |
| Services | Implements application operations and business logic. |
| Repositories | Handles data access when required. |

Components are designed to remain independent and communicate through simple, well-defined interfaces.

## HTTP Integration

One of the main goals of Acxius AI is compatibility with services beyond the Acxius ecosystem.

Acxius AI should be able to communicate with services regardless of their implementation language or internal architecture, as long as they expose compatible interfaces.

The initial HTTP integration is designed around:

- GET
- POST
- PUT
- DELETE

Additional communication capabilities include:

- HTTP and HTTPS.
- JSON request and response handling.
- Custom headers.
- Authentication.
- Request parameters and payloads.
- Timeout configuration.
- HTTP status and connection error handling.

This approach allows Acxius AI to interact with services built using technologies such as C++, Python, Java, JavaScript, and other platforms.

## Agent and Tools

Agents are responsible for coordinating interactions between AI models and available tools.

Tools expose operations that an agent can use to interact with services and perform tasks.

Example of the intended interface:

```cpp
auto model = AcxiusModel();

auto tools = {
    create,
    get,
    update,
    remove
};

Agent agent(model, tools);
```

The example represents the intended API design. The implementation will evolve incrementally.

## Acxius Ecosystem

Acxius AI is an independent component of the broader Acxius ecosystem.

The ecosystem is composed of three main projects:

### Acxius Engine

Responsible for language processing and code interpretation.

### Acxius Runtime

Responsible for execution lifecycle management, sessions, environments, and execution contexts.

### Acxius AI

Responsible for AI integration, models, agents, tools, and communication with internal and external services.

Acxius AI can operate independently and does not require the Engine or Runtime to integrate with external services.

When needed, it can communicate with these components through defined interfaces.

## Technology Stack

- **Language:** C++20
- **Build System:** CMake
- **Communication:** HTTP / HTTPS
- **Data Exchange:** JSON
- **Development Approach:** Modular architecture and incremental implementation.

## Development Principles

Acxius AI follows a few fundamental principles:

- Keep modules small and focused.
- Maintain clear separation of responsibilities.
- Prefer simple interfaces and direct communication.
- Support integration with external services.
- Avoid unnecessary dependencies and abstractions.
- Keep components independent.
- Implement and validate functionality incrementally.

## Project Roadmap

The project will evolve through small, functional implementations.

Planned development stages:

1. Establish the project structure and build configuration.
2. Implement the initial AI model interface.
3. Implement the Agent.
4. Define and register Tools.
5. Implement HTTP communication.
6. Support external API integration.
7. Implement Services and Repository integration.
8. Explore integration with Acxius Engine and Runtime.

The roadmap may evolve as the architecture and requirements become clearer.

## Getting Started

### Requirements

Before building the project, make sure you have:

- A C++ compiler with C++20 support.
- CMake.
- Git.

### Clone the Repository

```bash
git clone <repository-url>
cd acxius-ai
```

### Configure the Project

```bash
cmake -S . -B build
```

### Build

```bash
cmake --build build
```

Build instructions will be expanded as the initial implementation becomes available.

## Contributing

Contributions are welcome!

Acxius AI is being developed as an open-source project for developers interested in artificial intelligence, agents, API integration, and modular C++ software architecture.

When contributing:

- Understand the existing architecture.
- Keep changes focused.
- Avoid unnecessary abstractions.
- Preserve module independence.
- Build and validate changes before submitting them.
- Use clear and descriptive commit messages.

## Project Status

Acxius AI is in its initial architecture and planning phase.

The project is currently defining its modular structure, component responsibilities, and integration strategy.

Features will be implemented incrementally, prioritizing a simple and functional foundation before expanding the architecture.

## License

A license has not yet been specified for this repository. Until a license is added, the project remains subject to the default copyright restrictions.

---

**Acxius AI — Connecting intelligence, tools, and services.**