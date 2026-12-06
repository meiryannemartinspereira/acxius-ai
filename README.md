# Acxius AI

**Acxius AI** is an independent, modular automation and operations system developed in C++20. It provides its own command language, functional agents, reusable tools, data operations, and integrations with internal and external services.

The project aims to offer a simple interface for defining resources, executing operations, managing data, and connecting different systems through a unified architecture.

AI is an optional capability that extends the system when deterministic processing is insufficient. The core functionality must remain independent of language models.

---

## 1. Vision

Acxius AI is designed to become an extensible system capable of:

- Defining and managing data resources.
- Executing reusable operations.
- Performing CRUD operations.
- Importing and exporting structured data.
- Connecting to internal and external APIs.
- Automating workflows.
- Using AI models when additional interpretation or reasoning is necessary.

The goal is to allow new resources, tools, and integrations to be added without requiring changes across multiple unrelated components.

The command interface should remain simple while the internal architecture handles the complexity.

---

## 2. Core Principles

The architecture follows these principles:

### Deterministic execution first

Operations should use predictable, rule-based execution whenever possible.

AI should not be required for basic functionality, data integrity, or application rules.

### Optional AI integration

Language models can assist with interpretation, inference, and other tasks that cannot be confidently resolved through deterministic rules.

The system must remain functional without an AI provider.

### Modular architecture

Each component has a clearly defined responsibility and communicates through explicit interfaces.

### Reusability

Tools, services, and operations should be reusable across different execution contexts.

### Extensibility

Adding a new resource or operation should not require modifying several unrelated parts of the system.

### Separation of concerns

Command interpretation, business rules, data persistence, AI integration, and external communication must remain independent responsibilities.

---

## 3. Architecture Overview

The architecture is organized into the following components:

```text
Acxius AI
│
├── Command
│   ├── Command Interface
│   └── Command Parser
│
├── Agent
│   └── Operation Coordination
│
├── Model
│   └── Optional AI Integration
│
├── Inference
│   └── Field Type Inference
│
├── Resources
│   ├── Resource
│   └── Resource Builder
│
├── Definitions
│   └── Definition Registry
│
├── Tools
│   ├── Tool Registry
│   └── Executable Operations
│
├── Services
│   └── Application Logic
│
├── Repositories
│   └── Data Persistence
│
└── Integrations
    └── HTTP Client / External APIs
```

This structure represents the intended architecture. Some components are already implemented, while others are part of the development roadmap.

---

## 4. Component Responsibilities

### Command

Represents instructions entered by the user.

The command layer is responsible for receiving and parsing the custom command language.

It should not infer data types, execute business rules, or communicate directly with databases.

Example:

```text
define Person(name, age, phone)
```

The parser transforms the instruction into a structured `Command`.

### Agent

Coordinates operations and connects the system's capabilities.

The Agent is responsible for:

- Understanding the operation context.
- Coordinating deterministic inference.
- Identifying unresolved information.
- Requesting AI assistance when necessary.
- Validating information returned by the AI layer.
- Coordinating the execution of the requested operation.

The Agent should not directly control database integrity, generate identifiers, or implement persistence logic.

### Model

Defines the abstraction for communication with AI models.

AI integration is optional and should be isolated from the core execution flow.

The Model layer can support different providers without coupling the rest of the system to a specific model.

### FieldTypeInference

Responsible for deterministic field type inference.

It should use general rules, patterns, regular expressions, and available evidence instead of relying on hardcoded conditions for individual field names.

When the available evidence is insufficient, the field remains unresolved.

The inference component does not depend on the command parser or on a specific AI provider.

### Resource

Represents a data structure defined within Acxius AI.

A Resource contains its name and its fields, including their inferred or explicitly defined types.

Example:

```text
Person
├── name: String
├── age: Integer
└── phone: String
```

### ResourceBuilder

Responsible for constructing Resource objects from structured information.

It should not interpret commands or independently decide field types.

### DefinitionRegistry

Stores and retrieves registered resource definitions.

It provides a centralized way to access the resources defined in the system.

### Tools

Represent executable capabilities available to agents.

Tools should be reusable and independent of the command interface.

Examples include:

- Creating records.
- Retrieving records.
- Updating records.
- Deleting records.
- Importing data.
- Exporting data.
- Calling external APIs.

### Services

Contain application-level operations and business rules.

They coordinate the work required to perform an operation without depending on how the user requested it.

### Repositories

Handle data persistence.

Repositories isolate storage mechanisms from application logic, allowing the system to evolve its storage implementation without coupling services to a specific database.

### Integrations

Provide communication with internal and external systems.

The initial HTTP integration is intended to support common REST operations, JSON, headers, authentication, timeouts, and error handling.

---

## 5. Hybrid Type Inference

Acxius AI uses a hybrid inference strategy.

The system first attempts to identify field types deterministically. AI is only requested when the deterministic process cannot confidently resolve a field.

### Inference flow

```text
Command
   │
   ▼
FieldTypeInference
   │
   ▼
Deterministic Rules
   │
   ├── Recognized
   │      │
   │      ▼
   │   Inferred Type
   │
   └── Unknown / Ambiguous
          │
          ▼
       Agent
          │
          ▼
      Optional AI Model
          │
          ▼
     Response Validation
          │
          ▼
      Resolved Type
```

### Example

User command:

```text
define Person(name, age, phone, taxId)
```

The parser produces a command containing the resource name and field names.

The deterministic inference component attempts to identify the types.

Possible result:

| Field | Type |
|---|---|
| name | String |
| age | Integer |
| phone | String |
| taxId | Unknown |

The unresolved field can be sent to the AI layer with the relevant context.

The Agent validates the response before accepting the inferred type.

If the response is invalid or inconclusive, the field remains `Unknown` or requires user confirmation.

**Important rules:**

- AI must not modify resource definitions directly.
- AI responses must be validated.
- Uncertain information must not be treated as fact.
- Deterministic inference must work without an AI provider.
- Field names alone are not always sufficient to determine a type.

---

## 6. Resource Definition

The command language should remain simple.

Users should not need to manually specify field types in ordinary resource definitions.

Example:

```text
define Person(name, age, phone)
define Product(name, price)
define Company(name, taxId)
```

Acxius AI is responsible for processing the definitions and resolving field types through its inference architecture.

The objective is to keep the interface intuitive while preserving structured and validated internal representations.

---

## 7. Data Operations

Acxius AI is intended to provide reusable CRUD operations:

| Operation | Purpose |
|---|---|
| CREATE | Create records |
| READ | Retrieve records |
| UPDATE | Modify existing records |
| DELETE | Remove records |

These operations should be implemented through reusable tools and services.

The same application logic should be available regardless of whether an operation originates from the command interface, an agent, or an external integration.

### Initial persistence strategy

The first implementation will prioritize in-memory storage to establish the complete execution flow.

Database persistence will be introduced incrementally.

SQLite is a planned initial database option, followed by the possibility of supporting PostgreSQL and other storage systems.

---

## 8. Import and Export

The system is intended to support structured data exchange.

Planned capabilities include:

- CSV import and export.
- Excel import and export.
- Data validation.
- Resource-based field mapping.
- Reusable import and export operations.

These capabilities should be implemented independently of the command interface and exposed through reusable tools and services.

---

## 9. HTTP and External Integrations

Acxius AI is designed to communicate with internal and external services.

The HTTP integration should provide a reusable communication layer.

Initial planned capabilities:

- GET
- POST
- PUT
- DELETE
- JSON serialization and deserialization.
- Custom headers.
- Authentication.
- Request timeouts.
- Error handling.

External API communication should be independent of the command parser and the AI model.

The Agent can coordinate integrations through available tools and services.

---

## 10. Independence from Acxius Engine and Runtime

Acxius AI is an independent project.

It does not depend on Acxius Engine or Acxius Runtime for its core operations.

Its command processing, agents, tools, resource management, persistence, and integrations are implemented within its own architecture.

Future communication with other Acxius ecosystem components may happen through explicit interfaces, such as HTTP APIs.

---

## 11. Technology

| Technology | Purpose |
|---|---|
| C++20 | Core implementation |
| CMake | Build system |
| CTest | Automated tests |
| HTTP | External communication |
| JSON | Structured data exchange |
| AI Models | Optional inference and assistance |

The architecture should avoid unnecessary dependencies and keep integrations replaceable.

---

## 12. Current Project Structure

The current implementation includes:

```text
acxius-ai/
│
├── CMakeLists.txt
│
├── src/
│   ├── command/
│   │   ├── command.hpp
│   │   ├── command_interface.cpp
│   │   ├── command_interface.hpp
│   │   ├── command_parser.cpp
│   │   └── command_parser.hpp
│   │
│   ├── definitions/
│   │   ├── definition_registry.cpp
│   │   └── definition_registry.hpp
│   │
│   ├── executor/
│   │   ├── command_executor.cpp
│   │   └── command_executor.hpp
│   │
│   ├── resources/
│   │   ├── resource.hpp
│   │   ├── resource_builder.cpp
│   │   └── resource_builder.hpp
│   │
│   ├── agent/
│   │   └── agent.hpp
│   │
│   ├── models/
│   │   └── model.hpp
│   │
│   └── main.cpp
│
└── tests/
    └── command_parser_test.cpp
```

This is the current project structure, not the final architecture. New modules will be introduced as their responsibilities are implemented.

---

## 13. Current Implementation Status

### Implemented

- C++20 project configuration with CMake.
- Command interface.
- Command parser.
- Structured Command representation.
- Resource and ResourceField models.
- FieldType enumeration.
- Unknown field type.
- ResourceBuilder.
- DefinitionRegistry.
- Command execution for resource definition and retrieval.
- Initial automated parser tests.

### In Development

- Deterministic field type inference.
- Agent orchestration.
- AI fallback integration.
- Resource definition validation.
- Expanded operation execution.

### Planned

- Tool abstraction and Tool Registry.
- Reusable CRUD operations.
- In-memory data storage.
- Services and Repositories.
- CSV and Excel import/export.
- HTTP client and REST integrations.
- Optional AI provider implementations.
- Expanded automated tests.

---

## 14. Development Roadmap

Development will prioritize completing a functional end-to-end flow before expanding the system.

### Phase 1 — Resource Definition

- Complete deterministic type inference.
- Integrate inference with Agent.
- Implement optional AI fallback.
- Validate and register resource definitions.

### Phase 2 — Data Operations

- Introduce reusable Tool interfaces.
- Implement Tool Registry.
- Implement in-memory storage.
- Implement CREATE, READ, UPDATE, and DELETE.
- Connect tools, services, and repositories.

### Phase 3 — Data Exchange

- CSV import and export.
- Excel import and export.
- Resource-based mapping and validation.

### Phase 4 — HTTP Integrations

- Implement HTTP client.
- Support REST operations.
- Add JSON handling.
- Support authentication and request configuration.
- Integrate external services through reusable tools.

### Phase 5 — AI Capabilities

- Implement AI provider integrations.
- Improve inference and contextual interpretation.
- Allow agents to use AI capabilities when necessary.
- Preserve deterministic execution as the foundation.

---

## 15. Build and Run

Configure the project:

```bash
cmake -S . -B build
```

Build:

```bash
cmake --build build
```

Run tests:

```bash
ctest --test-dir build --output-on-failure
```

Run Acxius AI:

```bash
./build/acxius-ai
```

---

## 16. Project Direction

Acxius AI is being developed as a modular system for data operations, automation, and integrations.

Its central idea is to combine:

- A simple command language.
- Deterministic execution.
- Functional agents.
- Reusable tools.
- Independent services and repositories.
- Optional AI capabilities.
- Extensible integrations.

AI should enhance the system, not become a requirement for its existence.

**Acxius AI — A modular system for intelligent operations and integrations.**
