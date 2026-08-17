# LiteBase - Custom Relational Database Management System

**LiteBase** is a lightweight, high-performance relational database management system (RDBMS) implemented in C++. Designed to implement database system internals, it incorporates a multi-layered storage engine, buffer pool management, in-memory catalogs, index acceleration, and an interactive SQL-like command frontend.

---

## 🛠️ System Architecture

LiteBase is structured in a clean, decoupled layered architecture resembling the designs of modern relational database engines:

```mermaid
graph TD
    UI[Interactive Frontend Client] --> FE[Frontend/Parser Layer]
    FE --> Alg[Algebra Layer]
    FE --> Schema[Schema Layer]
    Alg --> BA[Block Access Layer]
    Schema --> BA
    BA --> BTree[B+ Tree Index Layer]
    BA --> Cache[In-Memory Cache Layer]
    BA --> Buf[Buffer Pool Manager]
    Cache --> Buf
    Buf --> Disk[Disk Abstraction Layer]
```

### 1. Frontend & Parsing Layer (`FrontendInterface/`, `Frontend/`)
- Parses user inputs using pre-compiled regular expressions (`RegexHandler`).
- Maps SQL-like DDL and DML statements into executable program functions.
- Supports interactive terminal execution and batch script execution using the `RUN <filename>` command.

### 2. Relational Algebra Layer (`Algebra/`)
- Implements physical relational algebra operators: selection (`SELECT`), projection (`PROJECT`), and join (`JOIN`).
- Directly interfaces with the Block Access layer to fetch/update records.

### 3. Schema & Catalog Layer (`Schema/`)
- Manages logical structures of tables (relations) and columns (attributes).
- Provides DDL APIs for creating tables, dropping tables, creating indexes, and renaming columns/tables.

### 4. B+ Tree Indexing Layer (`BPlusTree/`)
- Accelerates search queries by indexing table attributes.
- Implements leaf nodes and internal nodes, managing B+ tree search, insert, creation, and destruction.
- Lowers search complexity from linear scan ($O(N)$) to logarithmic lookup ($O(\log N)$).

### 5. In-Memory Cache Layer (`Cache/`)
- Caches schema metadata (`Relation Catalog` and `Attribute Catalog`) to avoid constant disk reads.
- Holds open tables within an active session cache table (`OpenRelTable`).

### 6. Buffer Pool Manager (`Buffer/`)
- Implements an in-memory block buffer pool (`StaticBuffer`) managing dirty block writes and cache eviction strategies.
- Eliminates redundant block I/O by keeping frequently accessed blocks cached in memory.

### 7. Disk Abstraction Layer (`Disk_Class/`)
- Simulates a raw hardware storage disk by writing block contents (2048 bytes per block) to a local binary file.
- Abstrahers block reads/writes into static `readBlock()` and `writeBlock()` operations.

---

## 💻 Supported Commands

LiteBase provides a rich set of command shell interactions:

### DDL Commands (Data Definition Language)
- **Create Table**: `CREATE TABLE <table_name> ( <attr1> STR|NUM, <attr2> STR|NUM, ... );`
- **Drop Table**: `DROP TABLE <table_name>;`
- **Create Index**: `CREATE INDEX ON <table_name> . <attr_name>;`
- **Drop Index**: `DROP INDEX ON <table_name> . <attr_name>;`
- **Open / Close Table**: `OPEN TABLE <table_name>;` / `CLOSE TABLE <table_name>;`
- **Rename Table / Column**: `ALTER TABLE RENAME <old_table> TO <new_table>;` / `ALTER TABLE RENAME <table_name> COLUMN <old_col> TO <new_col>;`

### DML Commands (Data Manipulation Language)
- **Insert Values**: `INSERT INTO <table_name> VALUES ( <val1>, <val2>, ... );`
- **Insert from File**: `INSERT INTO <table_name> VALUES FROM <filename>.csv;`
- **Select All**: `SELECT * FROM <src_table> INTO <dest_table>;`
- **Select with Where Clause**: `SELECT * FROM <src_table> INTO <dest_table> WHERE <attr> <op> <value>;`
- **Project Attribute List**: `SELECT <attr1>, <attr2> FROM <src_table> INTO <dest_table>;`
- **Join Tables**: `SELECT * FROM <table1> JOIN <table2> INTO <dest_table> WHERE <table1>.<attr1> = <table2>.<attr2>;`

---

## 🚀 Building and Running

### Prerequisites
- C++ Compiler (GCC/G++ supporting C++11 or higher)
- GNU Readline Library (for CLI line history and auto-complete)

### Compilation
Build the application binaries using the provided `Makefile`:

- **Production/Release Mode**:
  ```bash
  make
  ```
- **Debug Mode**:
  ```bash
  make mode=debug
  ```
- **Clean Build Artifacts**:
  ```bash
  make clean
  ```

### Running the Database CLI
Execute the compiled binary:
```bash
./litebase
```
