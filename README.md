# toydb

A tiny experimental object database written in C (~400 LOC).

`toydb` is a minimal, educational storage engine that implements:

- **objects** (unique IDs with active/inactive state)
- **claims** (tags attached to objects)
- **properties** (string key-value pairs per object)
- **memberships** (group participation)
- **relationships** (links between objects)
- **components** (typed binary blobs)
- basic **serialization / deserialization** to a raw buffer

The goal of this project is not to be production-ready, but to show how
an object store / ECS-style database can be built from first principles
using only plain C and flat tables.

## Build

```sh
gcc -O2 -Wall -Wextra -std=c11 -o toydb src/toydb.c
````

Or, if you're using the provided `Makefile`:

```sh
make
```

## Run

```sh
./toydb
```

You should see log output as the example program:

* allocates in-memory tables
* inserts a `player` object and a `weapon` object
* attaches claims, properties, memberships, relationships, and a component
* serializes and deserializes the objects table

## Design

All tables use:

* fixed-capacity arrays, provided by the caller
* simple `init / insert / lookup / delete` APIs
* linear scans for simplicity and readability
* `serialize / deserialize` helpers that operate on raw buffers

This keeps the implementation compact and easy to read while still
touching on concepts used in real storage engines:

* object IDs
* separate tables for tags, properties, and relationships
* binary component storage
* explicit memory layout and capacity management

## Notes

This project is intentionally small so it can be read in a single sitting.
It's a sandbox for experimenting with:

* memory layout
* table-based storage
* manual persistence
* ECS-like object graphs

Feel free to fork, modify, or extend it with indexing, paging, or
different persistence strategies.
