# Acxius AI

**Acxius AI** is an independent, modular data management and execution system developed in C++20.

Its purpose is to receive data, understand its structure, organize resources, and execute operations through a simple and reusable architecture.

Acxius provides its own command language and is designed to support multiple input sources, data interpretation, reusable operations, and external integrations.

The system follows a deterministic-first approach: core operations must work reliably without depending on AI models.

AI will be introduced progressively as an optional capability to improve data interpretation and contextual understanding.

---

## 1. Core Principles

### Simplicity First

Build functional features before introducing additional abstractions or architectural complexity.

### Deterministic Execution

Basic operations, validation, and data integrity must not depend on AI.

### Modular Architecture

Each component must have a clear responsibility and communicate through defined interfaces.

### Reusability

The same operations should work across different input sources.

### Controlled Data Management

Data must be validated before being stored or modified. Uncertain interpretations must never be treated as confirmed information.

### Progressive Development

New capabilities should be introduced only when they are needed by the current implementation.

---

## 2. Initial Architecture

The initial architecture focuses on a small number of components working together.

```text
Acxius AI
│
├── Input
│   └── Command Interface
│
├── Command
│   ├── Command Parser
│   └── Command Representation
│
├── Executor
│   └── Command Executor
│
├── Resources
│   ├── Resource
│   └── Resource Builder
│
├── Definitions
│   └── Definition Registry
│
├── Data
│   ├── Data Service
│   └── Repository
│
└── Main
```

### Component Responsibilities

| Component | Responsibility |
|---|---|
| Command Interface | Receives user input |
| Command Parser | Interprets commands |
| Command | Represents parsed instructions |
| Command Executor | Coordinates command execution |
| Resource | Represents a data structure |
| Resource Builder | Constructs resources |
| Definition Registry | Registers and retrieves resources |
| Data Service | Applies data operation rules |
| Repository | Stores and retrieves records |
| Main | Starts the application |

Additional components will be introduced when required.

---

## 3. Initial Functional Flow

The first objective is to establish a complete execution flow.

```text
User Input
    |
    v
Command Interface
    |
    v
Command Parser
    |
    v
Command Executor
    |
    v
Resource Registry
    |
    v
Data Service
    |
    v
In-Memory Repository
    |
    v
Execution Result
```

Each stage must produce a predictable result.

The same internal execution logic should eventually support terminal commands, HTTP requests, and file imports.

---

## 4. Resource Management

Resources represent structured entities within Acxius.

A Resource contains a name and a collection of fields.

### Example

```text
define Person(name, age)
```

Expected result:

```text
Resource registered: Person
```

Field types do not need to be explicitly declared by the user.

Initially, fields can remain unresolved until deterministic type detection is introduced.

### Resource Responsibilities

- Represent structured data.
- Store field definitions.
- Support field types.
- Provide a foundation for future nested structures.

### Definition Registry

The Definition Registry stores and retrieves registered resources.

It must prevent invalid or duplicate definitions according to the applicable validation rules.

---

## 5. Data Operations

Acxius will provide reusable CRUD operations.

| Operation | Purpose |
|---|---|
| CREATE | Create records |
| READ | Retrieve records |
| UPDATE | Modify records |
| DELETE | Remove records |

These operations will be implemented through a Data Service and a Repository.

The Data Service handles application rules and validation.

The Repository handles data storage and retrieval.

This separation allows storage implementations to change without rewriting the operation logic.

### Initial Storage

The first implementation will use in-memory storage.

This allows the complete data flow to be developed and tested without requiring an external database.

SQLite will be considered after the initial execution flow is stable.

---

## 6. First Functional Objective

The first milestone is to support the following complete scenario.

### 1. Define a Resource

```text
acxius> define Person(name, age)
Resource registered: Person
```

### 2. Create a Record

```text
acxius> create Person("Ana", 25)
Record created successfully.
```

### 3. Create Another Record

```text
acxius> create Person("Maria", 30)
Record created successfully.
```

### 4. Retrieve Records

```text
acxius> get Person()
```

Expected result:

```json
[
  {
    "id": "uuid-1",
    "name": "Ana",
    "age": 25
  },
  {
    "id": "uuid-2",
    "name": "Maria",
    "age": 30
  }
]
```

The identifiers above are illustrative.

### 5. Validate Data

The system must ensure that:

- Records cannot be created for undefined resources.
- Field counts are validated.
- Values respect their expected types.
- Each record receives a unique identifier.
- Invalid operations do not modify stored data.
- Records remain available during the application session.

This scenario is the foundation for the next development stages.

---

## 7. Data Understanding

After establishing the initial CRUD flow, Acxius will progressively introduce deterministic data interpretation.

The initial supported types will be:

- String
- Integer
- Decimal
- Boolean
- Null

Additional types such as UUID, Date, and DateTime may be introduced later.

### Type Detection

The system should recognize native value representations without relying exclusively on field names.

Examples:

| Value | Detected type |
|---|---|
| `"Ana"` | String |
| `25` | Integer |
| `150.90` | Decimal |
| `true` | Boolean |
| `null` | Null |

### Type Inference

Type inference will use available evidence, such as:

- Field names.
- Value representations.
- Value formats.
- Existing resource definitions.
- Repeated observations.

When the available evidence is insufficient, the field must remain unresolved.

Semantic interpretation and contextual analysis will be introduced progressively.

---

## 8. Controlled Intelligence

AI is an optional extension of Acxius, not a requirement for its core functionality.

The initial implementation will prioritize deterministic processing.

Later, an Agent may coordinate data interpretation and request assistance from an AI model when deterministic rules cannot confidently resolve an input.

### Possible AI Responsibilities

- Interpret unfamiliar field names.
- Analyze ambiguous data.
- Suggest possible data types.
- Identify relationships between resources.
- Interpret natural-language instructions.

### Safety Rules

- AI cannot directly modify registered resources.
- AI suggestions must be validated.
- Uncertain information must remain identifiable.
- AI cannot bypass application validation.
- Persistence operations must follow deterministic rules.
- Structural changes must follow explicit validation policies.

The system must remain fully operational without an AI provider.

---

## 9. Input Sources and Integrations

Acxius will progressively support different input sources.

Planned sources:

- Terminal commands.
- HTTP requests.
- JSON documents.
- CSV files.
- Excel spreadsheets.
- External APIs.

Each input source will have its own adapter.

Adapters will translate incoming information into a common internal representation.

Business rules and data operations must remain independent of the input source.

### Future HTTP Example

```http
POST /data
Content-Type: application/json
```

```json
{
  "name": "Ana",
  "age": 25
}
```

The HTTP interface should eventually use the same Data Service and Repository as terminal commands.

HTTP must remain an integration layer, not the center of the architecture.

---

## 10. Development Roadmap

Development will follow functional milestones.

Each milestone should produce something executable and testable before introducing additional complexity.

### Phase 1 — Complete the Initial Execution Flow

- Connect Command Parser and Command Executor.
- Connect Resource Builder and Definition Registry.
- Introduce Data Service.
- Introduce In-Memory Repository.
- Implement CREATE.
- Implement READ.
- Integrate the complete flow.

**Goal:** Define, create, and retrieve records through the terminal.

### Phase 2 — Complete CRUD

- Implement UPDATE.
- Implement DELETE.
- Generate unique record identifiers.
- Validate fields and values.
- Prevent invalid operations from modifying data.
- Expand automated tests.

**Goal:** Complete basic data management.

### Phase 3 — Data Understanding

- Introduce native type detection.
- Implement deterministic type inference.
- Represent unresolved field types.
- Improve data validation.
- Support more structured values progressively.

**Goal:** Understand incoming data without requiring explicit type declarations.

### Phase 4 — Persistence

- Introduce SQLite.
- Implement persistent repositories.
- Preserve the existing Data Service interface.
- Test data integrity and retrieval.

**Goal:** Store records beyond the application session.

### Phase 5 — HTTP and Data Exchange

- Introduce HTTP input.
- Implement JSON processing.
- Support POST, GET, PUT, and DELETE.
- Add request validation and error handling.
- Introduce CSV and Excel import/export.

**Goal:** Make the same operations available to external systems.

### Phase 6 — Agents and Optional AI

- Introduce Agent coordination.
- Add AI provider abstraction.
- Implement optional AI-assisted interpretation.
- Validate model responses.
- Introduce contextual analysis progressively.

**Goal:** Extend data understanding without compromising deterministic execution.

### Future Direction

- Dynamic resource discovery.
- Controlled schema evolution.
- Nested structures and relationships.
- Reusable Tool Registry.
- Multi-step workflow coordination.
- More advanced autonomous operations.

These are long-term capabilities and are not prerequisites for the initial implementation.

---

## 11. Development and Testing Strategy

The project follows a practical development cycle:

```text
Implement
    |
    v
Build
    |
    v
Run Tests
    |
    v
Validate Execution
    |
    v
Commit
    |
    v
Next Feature
```

Development rules:

1. Implement one functional change at a time.
2. Prefer complete execution scenarios over isolated abstractions.
3. Keep component responsibilities clear.
4. Avoid unnecessary dependencies.
5. Validate changes before committing.
6. Introduce additional complexity only when justified by a real requirement.

Automated tests should cover both individual components and integrated execution flows.

---

## 12. Technology

| Technology | Purpose |
|---|---|
| C++20 | Core implementation |
| CMake | Build system |
| CTest | Automated testing |
| JSON | Structured data exchange |
| HTTP | External communication |
| SQLite | Planned initial persistent storage |
| AI Models | Optional interpretation |

The project should avoid unnecessary dependencies and keep external integrations replaceable.

---

## 13. Current Project Structure

The project is organized around the components currently being implemented.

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
│   └── main.cpp
│
└── tests/
    └── command_parser_test.cpp
```

The structure will evolve as new functional components are introduced.

Directories and abstractions should not be created before they are needed.

---

## 14. Build and Run

Configure:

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

## 15. Project Direction

Acxius AI is being developed as an independent system for understanding data, organizing resources, and executing operations.

Its development starts with a simple and reliable foundation:

- A custom command language.
- Structured resources.
- Deterministic validation.
- Reusable data operations.
- In-memory storage.
- A modular execution flow.

From this foundation, the system will progressively evolve to support persistent storage, multiple input sources, data interpretation, external integrations, and optional AI capabilities.

The priority is not to implement every planned capability immediately.

The priority is to build a reliable system, one complete and testable feature at a time.

**Acxius AI — Understand data. Organize resources. Execute operations.**
