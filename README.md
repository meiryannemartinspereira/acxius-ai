# Acxius AI

**Acxius AI** is an independent, modular intelligent operations system developed in C++20.

It is designed to understand data, interpret structures, organize resources, execute operations, and integrate different systems through a unified architecture.

Acxius AI provides its own command language, functional agents, reusable tools, data interpretation capabilities, and integrations with internal and external services.

Its central idea is to receive information from different sources, understand what that information represents, and determine how it can be organized and used.

AI is an optional capability that extends the system when deterministic processing is insufficient. The core functionality must remain independent of language models.

---

## 1. Vision

Acxius AI aims to become an intelligent system capable of understanding and operating on data from different sources.

Rather than requiring users to manually define every structure, type, and operation, Acxius should progressively develop the ability to interpret incoming information, identify its structure, recognize its meaning, and organize it into reusable resources.

The system is designed to evolve toward the following capabilities:

- Understanding data received from different sources.
- Recognizing structures, values, types, and relationships.
- Inferring field types and semantic meanings.
- Discovering and proposing new resources.
- Managing dynamic and evolving schemas.
- Executing reusable data operations.
- Importing and exporting structured information.
- Connecting to internal and external APIs.
- Coordinating agents, tools, and services.
- Understanding objectives and organizing operations to achieve them.
- Using AI models when additional interpretation or reasoning is necessary.

The command interface should remain simple while the internal architecture handles the complexity.

The long-term objective is to allow users to describe what they need while Acxius determines how to interpret, organize, and execute the required operations.

---

## 2. Core Principles

### Deterministic execution first

Operations should use predictable, rule-based execution whenever possible.

AI should not be required for basic functionality, data integrity, validation, or application rules.

### Intelligent data understanding

Acxius should not depend exclusively on predefined field names or manually registered structures.

It should progressively develop the ability to understand new data through structural analysis, native type detection, semantic interpretation, context, and available evidence.

### Optional AI integration

Language models can assist with interpretation, inference, contextual understanding, planning, and other tasks that cannot be confidently resolved through deterministic processing.

The system must remain functional without an AI provider.

### Modular architecture

Each component has a clearly defined responsibility and communicates through explicit interfaces.

### Reusability

Tools, services, and operations should be reusable across different execution contexts and input sources.

### Extensibility

Adding new resources, interpreters, tools, operations, or integrations should not require modifying several unrelated components.

### Source independence

The origin of incoming data should not determine the business logic used to process it.

Terminal commands, HTTP requests, files, and external services should converge on shared internal representations and operations.

### Separation of concerns

Input handling, data interpretation, business rules, execution, persistence, AI integration, and external communication must remain independent responsibilities.

### Controlled intelligence

An interpretation is not automatically a fact.

Inferred information must be validated, uncertainty must be represented, and structural changes or sensitive operations must follow explicit policies.

---

## 3. Architectural Overview

The architecture is organized around five major capabilities:

1. Data Input and Normalization.
2. Data Understanding.
3. Resource and Schema Management.
4. Agents, Tools, and Execution.
5. Integrations and Persistence.

```text
Acxius AI
│
├── Inputs
│   ├── Command Interface
│   ├── HTTP / REST
│   ├── File Import
│   └── External Systems
│
├── Adapters
│   ├── Command Adapter
│   ├── HTTP Adapter
│   ├── File Adapter
│   └── Integration Adapter
│
├── Data Understanding
│   ├── Data Parser
│   ├── Type Detector
│   ├── Field Type Inference
│   ├── Semantic Analyzer
│   ├── Context Analyzer
│   └── Evidence Analysis
│
├── Resources
│   ├── Resource
│   ├── Resource Builder
│   ├── Schema Management
│   └── Definition Registry
│
├── Agent
│   ├── Operation Coordination
│   ├── Context Management
│   └── Optional AI Assistance
│
├── Models
│   └── AI Provider Abstraction
│
├── Tools
│   ├── Tool Interface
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
    ├── HTTP Client
    └── External APIs
```

This structure represents the intended architecture. Some components are already implemented, while others are part of the development roadmap.

---

## 4. Data Input and Normalization

Acxius should receive information from different sources without coupling its internal operations to a specific input mechanism.

### Supported and planned input sources

- Custom command language.
- HTTP requests and REST APIs.
- JSON documents.
- CSV files.
- Excel spreadsheets.
- Internal services.
- External systems.
- Future integrations.

Each input source should have its own adapter.

Adapters are responsible for receiving and translating incoming information into a common internal representation.

The same operation should be reusable regardless of whether its input originated from the terminal, HTTP, a file, or another service.

### Example: Terminal

```text
define Person(name, age, phone)

create Person("Ana", 33, "980989088080")
```

### Example: HTTP

```http
POST /data
Content-Type: application/json
```

```json
{
  "name": "Ana",
  "age": 33,
  "phone": "980989088080"
}
```

Both inputs should eventually reach the same internal processing and execution layers.

The input source should not need to implement its own version of the business operation.

---

## 5. Data Understanding

Data Understanding is a central capability of Acxius AI.

Its purpose is to interpret incoming information, recognize its structure, identify types, analyze semantic meaning, and gather contextual evidence.

The system should not be limited to predefined field names or previously registered resources.

It should progressively develop the ability to interpret unfamiliar data.

### 5.1 Structural Analysis

Identifies the structure of incoming information.

Examples:

- Objects.
- Arrays.
- Nested objects.
- Collections.
- Primitive values.
- Null values.
- Repeated structures.

### 5.2 Native Type Detection

Recognizes the native representation of values.

Initial types include:

- String.
- Integer.
- Decimal.
- Boolean.
- Null.
- Object.
- Array.

Additional types such as UUID, Date, and DateTime may be introduced as the internal data model evolves.

### 5.3 Field Type Inference

Determines the most appropriate field type using available evidence.

The inference process should consider:

- Field names.
- Naming patterns.
- Value representations.
- Value formats.
- Existing resource definitions.
- Related fields.
- Contextual information.
- Repeated observations.

It should use general rules and patterns instead of hardcoded conditions for individual field names.

When evidence is insufficient, the result must remain unresolved rather than inventing a type.

### 5.4 Semantic Analysis

Attempts to understand what fields and values represent.

For example:

| Field | Native type | Possible meaning |
|---|---|---|
| name | String | Person's name |
| age | Integer | Age |
| phone | String | Telephone number |
| total | Decimal | Monetary amount |
| active | Boolean | Active status |
| createdAt | String | Possible date and time |

Native types and semantic meanings must remain separate.

A string containing digits is not necessarily a number. A numeric value is not necessarily a quantity suitable for mathematical operations.

### 5.5 Context Analysis

Uses relationships between fields, existing resources, previous observations, and available domain information to improve interpretation.

For example, an object containing `city` and `state` inside an `address` field may represent an address structure.

Context should help resolve ambiguity without replacing validation.

### 5.6 Evidence and Uncertainty

The interpretation process should preserve information about the evidence used to reach a conclusion.

The system should distinguish:

- Recognized information.
- Inferred information.
- Ambiguous information.
- Unknown information.
- User-confirmed information.

This distinction is important for reliable schema evolution and data validation.

---

## 6. Hybrid Intelligence

Acxius uses a deterministic-first strategy with optional AI assistance.

The system should attempt to resolve information using available rules and evidence before requesting assistance from a language model.

### Interpretation flow

```text
Incoming Data
     │
     ▼
Data Understanding
     │
     ▼
Structural Analysis
     │
     ▼
Native Type Detection
     │
     ▼
Semantic and Context Analysis
     │
     ▼
Evidence Evaluation
     │
     ▼
Is the interpretation sufficient?
     │
     ├── Yes
     │    │
     │    ▼
     │  Deterministic Result
     │
     └── No
          │
          ▼
        Agent
          │
          ▼
     Optional AI Model
          │
          ▼
     Validate AI Response
          │
          ▼
     Enriched Interpretation
          │
          ▼
     Unified Data Representation
```

### AI responsibilities

AI models may assist with:

- Understanding unfamiliar field names.
- Interpreting ambiguous structures.
- Identifying possible domain concepts.
- Suggesting resource relationships.
- Understanding natural-language instructions.
- Proposing operations.
- Planning more complex workflows.

### AI restrictions

- AI must not directly modify resource definitions.
- AI responses must be validated.
- Uncertain information must not be treated as fact.
- AI must not control persistence integrity.
- Deterministic execution must remain available without an AI provider.
- Important operations must follow explicit authorization and validation policies.

The Agent coordinates AI usage and evaluates its results.

The Model abstraction should allow different providers without coupling the rest of the system to a specific implementation.

---

## 7. Resource and Schema Management

Resources represent structured entities within Acxius AI.

They may contain fields, nested objects, collections, and relationships.

The Resource model should evolve beyond a simple list of primitive fields to support more complex data structures.

### Example

```json
{
  "name": "Ana",
  "age": 33,
  "phone": "980989088080",
  "address": {
    "city": "São Luís",
    "state": "MA"
  }
}
```

The system should be able to recognize the nested structure and propose an appropriate Resource representation.

### Dynamic Resource Discovery

Acxius should progressively support identifying structures from incoming data, even when the user has not explicitly defined a Resource beforehand.

The system may:

1. Receive an unfamiliar document.
2. Analyze its structure.
3. Identify fields and values.
4. Infer possible types and meanings.
5. Identify nested objects and collections.
6. Propose a Resource definition.
7. Validate the proposed structure.
8. Register the Resource according to the applicable policy.

### Schema Evolution

Resources should support controlled evolution.

When new fields appear, the system must distinguish between:

- Fields accepted only in an individual document.
- Fields proposed as additions to a Resource.
- Fields validated and incorporated into the official definition.

The intended direction is a hybrid schema model: flexible enough to accommodate different documents, while maintaining control over registered definitions and data integrity.

Schema evolution must not happen silently as an uncontrolled side effect of incoming requests.

### ResourceBuilder

Responsible for constructing Resource objects from structured and validated information.

It should not independently interpret commands or determine semantic types.

### DefinitionRegistry

Stores and retrieves registered resource definitions.

It provides a centralized way to access resources and their schemas.

---

## 8. Agents and Operation Coordination

The Agent coordinates Acxius capabilities.

It should not become a container for all business logic or data interpretation rules.

Its responsibilities include:

- Understanding the operation context.
- Coordinating data interpretation.
- Requesting AI assistance when necessary.
- Validating AI suggestions.
- Identifying the tools required for an operation.
- Coordinating execution.
- Managing unresolved information.
- Requesting confirmation when necessary.

Over time, Agents may evolve from coordinating individual operations to organizing multi-step workflows.

### Future objective: Goal-oriented execution

Acxius should progressively develop the ability to understand objectives and organize the operations needed to achieve them.

For example:

> Receive sales data from this API, identify customers, organize orders, relate products, and make the information available for consultation.

The system should eventually be capable of:

1. Interpreting the requested objective.
2. Identifying the required data sources.
3. Discovering or proposing resources.
4. Identifying the necessary tools.
5. Organizing an execution plan.
6. Validating important decisions.
7. Requesting authorization when necessary.
8. Executing the workflow.
9. Returning the result.

This is a long-term capability, not an assumption about the current implementation.

---

## 9. Tools, Services, and Repositories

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
- Transforming information.
- Validating data.

A Tool Registry should allow tools to be registered and discovered without requiring the Agent to know every implementation in advance.

### Services

Contain application-level operations and business rules.

They coordinate the work required to perform an operation without depending on how the user requested it.

### Repositories

Handle data persistence.

Repositories isolate storage mechanisms from application logic, allowing the system to evolve its storage implementation without coupling services to a specific database.

The same services should be reusable regardless of the underlying storage mechanism.

---

## 10. Data Operations

Acxius AI is intended to provide reusable CRUD operations.

| Operation | Purpose |
|---|---|
| CREATE | Create records |
| READ | Retrieve records |
| UPDATE | Modify existing records |
| DELETE | Remove records |

These operations should be implemented through reusable tools and services.

The same application logic should be available regardless of whether an operation originates from the command interface, an agent, an HTTP request, or an external integration.

### Initial persistence strategy

The first implementation will prioritize in-memory storage to establish a complete execution flow.

Database persistence will be introduced incrementally.

SQLite is a planned initial database option, followed by the possibility of supporting PostgreSQL and other storage systems.

### Storage independence

The internal data representation should not be tied to a specific database model.

Acxius should be capable of supporting relational and non-relational storage mechanisms through repository abstractions.

Its internal representation may be document-oriented and flexible without requiring the system to use exclusively NoSQL databases.

---

## 11. Import and Export

The system is intended to support structured data exchange.

Planned capabilities include:

- CSV import and export.
- Excel import and export.
- JSON processing.
- Data validation.
- Automatic structure analysis.
- Resource-based field mapping.
- Reusable import and export operations.

Importers should use the Data Understanding capabilities rather than implementing independent and duplicated type inference logic.

These capabilities should be exposed through reusable tools and services.

---

## 12. HTTP and External Integrations

Acxius AI is designed to communicate with internal and external services.

HTTP is an important input and integration mechanism, but it should not become the center of the internal architecture.

The HTTP integration should provide a reusable communication layer.

Initial planned capabilities:

- GET.
- POST.
- PUT.
- DELETE.
- JSON serialization and deserialization.
- Custom headers.
- Authentication.
- Request timeouts.
- Error handling.

Incoming HTTP data should pass through the same normalization and interpretation capabilities used by other input sources.

External API communication should be independent of the command parser and the AI model.

The Agent can coordinate integrations through available tools and services.

### Example

```http
POST /data
Content-Type: application/json
```

```json
{
  "customer": "Ana",
  "total": 150.90,
  "items": [
    {
      "product": "Notebook",
      "quantity": 1
    }
  ]
}
```

Acxius should progressively develop the ability to recognize the structure, infer possible meanings, identify nested collections, and propose appropriate resources.

The interpretation must be validated before it is used to modify registered definitions or execute operations.

---

## 13. Independence from Acxius Engine and Runtime

Acxius AI is an independent project.

It does not depend on Acxius Engine or Acxius Runtime for its core operations.

Its command processing, agents, data understanding, resources, tools, persistence, and integrations are implemented within its own architecture.

Future communication with other Acxius ecosystem components may happen through explicit interfaces, such as HTTP APIs.

---

## 14. Technology

| Technology | Purpose |
|---|---|
| C++20 | Core implementation |
| CMake | Build system |
| CTest | Automated tests |
| HTTP | External communication |
| JSON | Structured data exchange |
| AI Models | Optional interpretation and assistance |

The architecture should avoid unnecessary dependencies and keep integrations replaceable.

---

## 15. Current Project Structure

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

This is the current project structure, not the final architecture.

New modules will be introduced as their responsibilities are implemented.

---

## 16. Current Implementation Status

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

### Initial Interfaces

- Agent abstraction.
- Model abstraction for optional AI integration.

These interfaces are initial foundations and are not yet integrated into a complete intelligent execution flow.

### In Development

- Deterministic field type inference.
- Data interpretation architecture.
- Agent orchestration.
- Resource definition validation.
- Expanded operation execution.

### Planned

- Structural data analysis.
- Native type detection.
- Semantic and contextual analysis.
- Unified internal data representation.
- Dynamic resource discovery.
- Controlled schema evolution.
- Nested objects and collections.
- Tool abstraction and Tool Registry.
- Reusable CRUD operations.
- In-memory data storage.
- Services and Repositories.
- CSV and Excel import/export.
- HTTP client and REST integrations.
- Optional AI provider implementations.
- Goal-oriented workflow execution.
- Expanded automated tests.

---

## 17. Development Roadmap

Development will prioritize establishing functional end-to-end flows while progressively expanding the system's capabilities.

The roadmap represents an evolutionary direction. Components may be developed and integrated incrementally rather than requiring an entire phase to be completed before another begins.

### Phase 1 — Data Understanding Foundation

- Define a unified internal data representation.
- Recognize primitive and structured values.
- Implement structural analysis.
- Implement deterministic type detection.
- Develop field type inference.
- Introduce semantic and contextual evidence progressively.
- Represent unresolved interpretations.

### Phase 2 — Resource and Schema Management

- Evolve the Resource model.
- Support nested objects and collections.
- Implement Resource construction from interpreted data.
- Introduce dynamic resource discovery.
- Implement controlled schema evolution.
- Validate and register resource definitions.

### Phase 3 — Agent and Intelligent Interpretation

- Integrate Agent with Data Understanding.
- Introduce optional AI fallback.
- Validate model responses.
- Improve contextual interpretation.
- Allow agents to coordinate available capabilities.

### Phase 4 — Data Operations

- Introduce reusable Tool interfaces.
- Implement Tool Registry.
- Implement in-memory storage.
- Implement CREATE, READ, UPDATE, and DELETE.
- Connect tools, services, and repositories.
- Reuse operations across different input sources.

### Phase 5 — Data Exchange and Integrations

- Implement JSON processing.
- CSV import and export.
- Excel import and export.
- HTTP client.
- REST operations.
- Authentication and request configuration.
- External service integrations.

### Phase 6 — Advanced Intelligence and Automation

- Improve natural-language interpretation.
- Discover relationships between resources.
- Interpret complex operational objectives.
- Plan multi-step workflows.
- Compose reusable tools.
- Coordinate execution across services.
- Introduce authorization and execution controls.
- Support more advanced autonomous operations.

Throughout all phases, deterministic execution and modularity remain fundamental architectural requirements.

---

## 18. Build and Run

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

## 19. Project Direction

Acxius AI is being developed as an intelligent, modular system for understanding data, organizing information, executing operations, and integrating different systems.

Its central idea is to combine:

- A simple command language.
- Multiple input sources.
- Intelligent data understanding.
- Deterministic inference.
- Contextual and semantic interpretation.
- Dynamic resource management.
- Functional agents.
- Reusable tools.
- Independent services and repositories.
- Optional AI capabilities.
- Extensible integrations.
- Goal-oriented execution.

The long-term objective is to create a system that does not merely receive instructions and execute predefined operations, but progressively develops the ability to understand information, recognize what needs to be done, organize the necessary resources, and coordinate the execution of complex processes.

**AI should enhance the system, not become a requirement for its existence.**

**Acxius AI — An intelligent system for understanding data and executing operations.**
