# Acxius AI

**An independent agent, automation, and AI integration ecosystem built in C++.**

Acxius AI is an open-source project focused on building an independent infrastructure for functional agents, command interpretation, tool execution, and AI model integration.

The project aims to provide a simple and extensible way to define data structures, execute operations, automate workflows, and interact with internal and external services through its own command language.

Acxius AI prioritizes deterministic execution and functional agents, minimizing the need for large language models (LLMs) in operations that can be handled through predefined logic, functions, and tools.

The system is designed to operate independently while remaining compatible with the broader Acxius ecosystem.

## Project Vision

Acxius AI aims to provide an independent foundation for building applications and automation systems through functional agents.

The central idea is to allow developers to define structures, describe operations, and execute commands through a dedicated language designed for the Acxius ecosystem.

Rather than depending on an LLM to interpret and execute every operation, Acxius uses its own command language, parser, resolver, agents, functions, and tool execution mechanisms.

AI models remain optional components that can extend the system when natural language interpretation, contextual reasoning, or content generation is needed.

The project focuses on:

- A dedicated command language.
- Functional and deterministic agents.
- Independent command interpretation and execution.
- Data structure definition and object creation.
- Tool registration and execution.
- Reusable CRUD operations.
- HTTP communication and API integration.
- Workflow orchestration.
- Optional AI model integration.
- Integration with internal and external services.
- Compatibility with the broader Acxius ecosystem.

## Core Concept

Acxius AI introduces its own command language, allowing developers to describe operations through a simple and consistent syntax.

The language is designed to express data structures, object creation, data manipulation, and execution instructions.

Example:

```text
define Person(name, age, phone)

create Person("Ana", 33, "344234243")
```

The system should be able to:

1. Receive the command.
2. Interpret its syntax.
3. Identify the requested operation and resource.
4. Resolve the appropriate tool.
5. Execute the corresponding function.
6. Construct the requested object.
7. Persist the data.
8. Return the execution result.

This mechanism allows Acxius to execute structured operations without requiring an LLM.

The command language will be developed and evolved as part of Acxius AI, independently of its implementation language.

## Command Language

The Acxius command language is a fundamental part of the project.

It is designed to provide a readable and expressive interface for defining structures and executing operations.

### Structure Definition

```text
define Person(name, age, phone)
```

Declares a data structure that Acxius can use to construct and manage objects.

### Object Creation

```text
create Person("Ana", 33, "344234243")
```

Constructs an instance of the registered structure and sends it to the persistence layer.

### Data Retrieval

```text
get Person(id: 1)
```

Retrieves an existing object.

### Data Update

```text
update Person(id: 1, age: 34)
```

Updates the specified fields of an existing object.

### Data Removal

```text
remove Person(id: 1)
```

Removes an existing object.

### HTTP Route Definition

```text
route POST "/people" -> create Person
```

Associates an HTTP route with an operation defined in Acxius.

These examples represent the initial direction of the language. Its syntax and execution mechanisms will evolve incrementally as the parser and runtime capabilities are implemented.

## Architecture

Acxius AI follows a modular architecture in which commands are interpreted and resolved into executable operations.

```text
Command Interface
       |
       v
 Command Parser
       |
       v
 Agent / Resolver
       |
       v
  Tool Registry
       |
       v
 Functions / Services
       |
       v
   Repositories
       |
       v
    Storage
```

AI models can optionally participate in the process when additional interpretation or generation capabilities are required.

### Core Components

| Component | Responsibility |
|---|---|
| Command Interface | Receives commands from terminals, applications, and other interfaces. |
| Command Language | Defines the syntax used to describe structures and operations. |
| Command Parser | Interprets commands and extracts operations, resources, and parameters. |
| Agent | Coordinates execution and manages operation workflows. |
| Resolver | Identifies the requested operation and its corresponding tool. |
| Tool Registry | Registers and locates available tools. |
| Functions | Executes specific operations and object construction. |
| Services | Implements application operations and business logic. |
| Repositories | Handles data access and persistence. |
| Model | Provides optional AI model integration. |
| HTTP Client | Handles communication with HTTP services and APIs. |

Components are designed to remain independent and communicate through simple, well-defined interfaces.

## Agents and Tools

Agents are responsible for coordinating operations and selecting the tools required to execute them.

Tools expose specific capabilities that agents can discover and execute.

The initial goal is to support deterministic operations through predefined functions and registered tools.

Agents should be able to execute operations independently of AI models whenever the requested task can be resolved through predefined logic.

This approach allows the system to perform structured operations with predictable behavior and minimal external dependencies.

## CRUD Operations

Acxius AI aims to provide a reusable mechanism for data operations.

The initial CRUD operations are:

- **CREATE:** Constructs and persists objects.
- **READ:** Retrieves and queries existing objects.
- **UPDATE:** Modifies existing objects.
- **DELETE:** Removes objects.

These operations should work with different data structures and storage implementations.

The goal is to avoid implementing the same execution logic for every resource.

## Storage

Acxius AI separates application operations from data persistence.

Repositories are responsible for providing access to stored data without exposing storage implementation details to agents and tools.

The initial implementation will use in-memory storage.

Future implementations may support:

- SQLite.
- PostgreSQL.
- MySQL.
- MongoDB.
- Other storage systems through compatible interfaces.

Changing the storage implementation should not require rewriting the agent or tool execution logic.

## HTTP Integration

Acxius AI will support communication with internal and external services regardless of their implementation language or internal architecture, provided they expose compatible interfaces.

Initial HTTP capabilities:

- GET
- POST
- PUT
- DELETE
- HTTP and HTTPS.
- JSON request and response handling.
- Custom headers.
- Authentication.
- Request parameters and payloads.
- Timeout configuration.
- HTTP status and connection error handling.

### Route Registration

Acxius aims to provide a declarative mechanism for associating operations with HTTP routes.

Example:

```text
route POST "/people" -> create Person
```

When a request reaches the registered route, Acxius should:

1. Identify the route and HTTP method.
2. Resolve the associated operation.
3. Receive and validate the request payload.
4. Construct the appropriate object.
5. Execute the corresponding service.
6. Persist the data.
7. Return the operation result.

The HTTP interface and command execution system should remain independent components.

## AI Model Integration

AI models are optional components of Acxius AI.

The project does not aim to make LLMs mandatory for every operation.

Instead, models can extend the system with capabilities such as:

- Natural language interpretation.
- Content generation.
- Contextual reasoning.
- Complex instruction interpretation.
- Code generation.

Deterministic operations should remain executable without model interaction.

This approach prioritizes independence, predictable behavior, performance, and reduced infrastructure requirements.

## Acxius Ecosystem

Acxius AI is an independent component of the broader Acxius ecosystem.

The ecosystem consists of three main projects:

### Acxius Engine

Responsible for language processing, parsing, and code interpretation and execution.

Acxius Engine provides an independent execution infrastructure that can be integrated with other components through defined interfaces.

### Acxius Runtime

Responsible for execution lifecycle management, sessions, environments, and execution contexts.

Acxius Runtime manages the execution environment independently of the application logic.

### Acxius AI

Responsible for its own command language, functional agents, tools, optional AI model integration, and communication with internal and external services.

Acxius AI maintains its own command interpretation and operation execution mechanisms.

It does not require Acxius Engine or Runtime to perform its core CRUD operations or communicate with external services.

When needed, Acxius AI can integrate with Engine and Runtime through well-defined interfaces.

The three projects remain independent and can evolve separately.

## Technology Stack

- Language: C++20.
- Build System: CMake.
- Command Interface: Acxius Command Language.
- Communication: HTTP / HTTPS.
- Data Exchange: JSON.
- Initial Storage: In-memory.
- Development Approach: Modular architecture and incremental implementation.

## Development Principles

Acxius AI follows these principles:

- Prefer deterministic execution over unnecessary AI model calls.
- Maintain an independent command language.
- Keep modules small and focused.
- Maintain clear separation of responsibilities.
- Prefer simple interfaces and direct communication.
- Avoid unnecessary dependencies and abstractions.
- Support multiple storage implementations.
- Keep components independent.
- Prioritize reusable functions and tools.
- Implement and validate functionality incrementally.

## Project Roadmap

The project will evolve through small, functional implementations.

Planned development stages:

1. Establish the project structure and build configuration.
2. Define the initial Acxius command language.
3. Implement the command parser.
4. Implement command interpretation and resolution.
5. Implement data structure registration.
6. Implement object construction.
7. Implement in-memory storage.
8. Implement the initial CRUD operations.
9. Implement the Agent and tool registry.
10. Implement HTTP communication and route registration.
11. Support external API integration.
12. Introduce optional AI model integration.
13. Explore integration with Acxius Engine and Runtime.

The roadmap may evolve as the architecture and requirements become clearer.

## Getting Started

### Requirements

- C++ compiler with C++20 support.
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

Acxius AI is being developed as an open-source project for developers interested in functional agents, command languages, automation, AI integration, API communication, and modular C++ software architecture.

When contributing:

- Understand the existing architecture.
- Keep changes focused.
- Avoid unnecessary abstractions.
- Preserve module independence.
- Build and validate changes before submitting them.
- Use clear and descriptive commit messages.

## Project Status

Acxius AI is in its initial architecture and implementation planning phase.

The project is currently defining its command language, command interpretation system, agent execution model, tool interfaces, and storage architecture.

Development will prioritize a functional deterministic execution foundation before introducing additional AI capabilities.

## License

A license has not yet been specified for this project.

Until a license is added, the project remains subject to the default copyright restrictions.

---

**Acxius AI — Connecting intelligence, agents, tools, and services.**
