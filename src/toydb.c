// toydb.c
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

// Constants
#define ODB_MAX_KEY_LEN 32
#define ODB_MAX_BLOB_SIZE 1024

// Objects table: stores unique object IDs
struct odb_object {
  uint64_t id;
  uint8_t active; // 0 = inactive, 1 = active
};

struct odb_objects {
  struct odb_object *items;
  size_t count;
  size_t capacity;
};
// Claims table: tags indicating roles
struct odb_claim {
  uint64_t object_id;
  char tag[ODB_MAX_KEY_LEN];
};

struct odb_claims {
  struct odb_claim *items;
  size_t count;
  size_t capacity;
};

// Properties table: key/value pairs
struct odb_property {
  uint64_t object_id;
  char key[ODB_MAX_KEY_LEN];
  char value[ODB_MAX_KEY_LEN];
};

struct odb_properties {
  struct odb_property *items;
  size_t count;
  size_t capacity;
};

// Memberships table: group participation
struct odb_membership {
  uint64_t object_id;
  char group[ODB_MAX_KEY_LEN];
};

struct odb_memberships {
  struct odb_membership *items;
  size_t count;
  size_t capacity;
};

// Relationships table: links between objects
struct odb_relationship {
  uint64_t source_id;
  uint64_t target_id;
  char type[ODB_MAX_KEY_LEN];
};

struct odb_relationships {
  struct odb_relationship *items;
  size_t count;
  size_t capacity;
};

// Components table: binary blobs
struct odb_component {
  uint64_t object_id;
  char type[ODB_MAX_KEY_LEN];
  uint8_t data[ODB_MAX_BLOB_SIZE];
  size_t data_size;
};

struct odb_components {
  struct odb_component *items;
  size_t count;
  size_t capacity;
};

// Objects table functions
void odb_objects_init(struct odb_objects *table, size_t capacity,
                      void *memory) {
  table->items = (struct odb_object *)memory;
  table->count = 0;
  table->capacity = capacity;
  memset(table->items, 0, capacity * sizeof(struct odb_object));
}

uint64_t odb_objects_insert(struct odb_objects *table) {
  if (table->count >= table->capacity)
    return 0;
  uint64_t id = table->count + 1;
  table->items[table->count].id = id;
  table->items[table->count].active = 1;
  table->count++;
  return id;
}

struct odb_object *odb_objects_lookup(struct odb_objects *table, uint64_t id) {
  for (size_t i = 0; i < table->count; i++) {
    if (table->items[i].id == id && table->items[i].active) {
      return &table->items[i];
    }
  }
  return NULL;
}

void odb_objects_delete(struct odb_objects *table, uint64_t id) {
  for (size_t i = 0; i < table->count; i++) {
    if (table->items[i].id == id && table->items[i].active) {
      table->items[i].active = 0;
      break;
    }
  }
}

size_t odb_objects_serialize(struct odb_objects *table, void *buffer,
                             size_t buffer_size) {
  size_t required = table->count * sizeof(struct odb_object);
  if (buffer_size < required)
    return 0;
  memcpy(buffer, table->items, required);
  return required;
}

size_t odb_objects_deserialize(struct odb_objects *table, void *buffer,
                               size_t buffer_size) {
  size_t count = buffer_size / sizeof(struct odb_object);
  if (count > table->capacity)
    return 0;
  memcpy(table->items, buffer, buffer_size);
  table->count = count;
  return buffer_size;
}

// Claims table functions
void odb_claims_init(struct odb_claims *table, size_t capacity, void *memory) {
  table->items = (struct odb_claim *)memory;
  table->count = 0;
  table->capacity = capacity;
  memset(table->items, 0, capacity * sizeof(struct odb_claim));
}

void odb_claims_insert(struct odb_claims *table, uint64_t object_id,
                       const char *tag) {
  if (table->count >= table->capacity)
    return;
  table->items[table->count].object_id = object_id;
  strncpy(table->items[table->count].tag, tag, ODB_MAX_KEY_LEN - 1);
  table->items[table->count].tag[ODB_MAX_KEY_LEN - 1] = '\0';
  table->count++;
}

struct odb_claim *odb_claims_lookup(struct odb_claims *table,
                                    uint64_t object_id, const char *tag) {
  for (size_t i = 0; i < table->count; i++) {
    if (table->items[i].object_id == object_id &&
        strcmp(table->items[i].tag, tag) == 0) {
      return &table->items[i];
    }
  }
  return NULL;
}

void odb_claims_delete(struct odb_claims *table, uint64_t object_id,
                       const char *tag) {
  for (size_t i = 0; i < table->count; i++) {
    if (table->items[i].object_id == object_id &&
        strcmp(table->items[i].tag, tag) == 0) {
      table->items[i] = table->items[table->count - 1];
      table->count--;
      break;
    }
  }
}

size_t odb_claims_serialize(struct odb_claims *table, void *buffer,
                            size_t buffer_size) {
  size_t required = table->count * sizeof(struct odb_claim);
  if (buffer_size < required)
    return 0;
  memcpy(buffer, table->items, required);
  return required;
}

size_t odb_claims_deserialize(struct odb_claims *table, void *buffer,
                              size_t buffer_size) {
  size_t count = buffer_size / sizeof(struct odb_claim);
  if (count > table->capacity)
    return 0;
  memcpy(table->items, buffer, buffer_size);
  table->count = count;
  return buffer_size;
}

// Properties table functions
void odb_properties_init(struct odb_properties *table, size_t capacity,
                         void *memory) {
  table->items = (struct odb_property *)memory;
  table->count = 0;
  table->capacity = capacity;
  memset(table->items, 0, capacity * sizeof(struct odb_property));
}

void odb_properties_insert(struct odb_properties *table, uint64_t object_id,
                           const char *key, const char *value) {
  if (table->count >= table->capacity)
    return;
  table->items[table->count].object_id = object_id;
  strncpy(table->items[table->count].key, key, ODB_MAX_KEY_LEN - 1);
  table->items[table->count].key[ODB_MAX_KEY_LEN - 1] = '\0';
  strncpy(table->items[table->count].value, value, ODB_MAX_KEY_LEN - 1);
  table->items[table->count].value[ODB_MAX_KEY_LEN - 1] = '\0';
  table->count++;
}

struct odb_property *odb_properties_lookup(struct odb_properties *table,
                                           uint64_t object_id,
                                           const char *key) {
  for (size_t i = 0; i < table->count; i++) {
    if (table->items[i].object_id == object_id &&
        strcmp(table->items[i].key, key) == 0) {
      return &table->items[i];
    }
  }
  return NULL;
}

void odb_properties_delete(struct odb_properties *table, uint64_t object_id,
                           const char *key) {
  for (size_t i = 0; i < table->count; i++) {
    if (table->items[i].object_id == object_id &&
        strcmp(table->items[i].key, key) == 0) {
      table->items[i] = table->items[table->count - 1];
      table->count--;
      break;
    }
  }
}

size_t odb_properties_serialize(struct odb_properties *table, void *buffer,
                                size_t buffer_size) {
  size_t required = table->count * sizeof(struct odb_property);
  if (buffer_size < required)
    return 0;
  memcpy(buffer, table->items, required);
  return required;
}

size_t odb_properties_deserialize(struct odb_properties *table, void *buffer,
                                  size_t buffer_size) {
  size_t count = buffer_size / sizeof(struct odb_property);
  if (count > table->capacity)
    return 0;
  memcpy(table->items, buffer, buffer_size);
  table->count = count;
  return buffer_size;
}

// Memberships table functions
void odb_memberships_init(struct odb_memberships *table, size_t capacity,
                          void *memory) {
  table->items = (struct odb_membership *)memory;
  table->count = 0;
  table->capacity = capacity;
  memset(table->items, 0, capacity * sizeof(struct odb_membership));
}

void odb_memberships_insert(struct odb_memberships *table, uint64_t object_id,
                            const char *group) {
  if (table->count >= table->capacity)
    return;
  table->items[table->count].object_id = object_id;
  strncpy(table->items[table->count].group, group, ODB_MAX_KEY_LEN - 1);
  table->items[table->count].group[ODB_MAX_KEY_LEN - 1] = '\0';
  table->count++;
}

struct odb_membership *odb_memberships_lookup(struct odb_memberships *table,
                                              uint64_t object_id,
                                              const char *group) {
  for (size_t i = 0; i < table->count; i++) {
    if (table->items[i].object_id == object_id &&
        strcmp(table->items[i].group, group) == 0) {
      return &table->items[i];
    }
  }
  return NULL;
}

void odb_memberships_delete(struct odb_memberships *table, uint64_t object_id,
                            const char *group) {
  for (size_t i = 0; i < table->count; i++) {
    if (table->items[i].object_id == object_id &&
        strcmp(table->items[i].group, group) == 0) {
      table->items[i] = table->items[table->count - 1];
      table->count--;
      break;
    }
  }
}

size_t odb_memberships_serialize(struct odb_memberships *table, void *buffer,
                                 size_t buffer_size) {
  size_t required = table->count * sizeof(struct odb_membership);
  if (buffer_size < required)
    return 0;
  memcpy(buffer, table->items, required);
  return required;
}

size_t odb_memberships_deserialize(struct odb_memberships *table, void *buffer,
                                   size_t buffer_size) {
  size_t count = buffer_size / sizeof(struct odb_membership);
  if (count > table->capacity)
    return 0;
  memcpy(table->items, buffer, buffer_size);
  table->count = count;
  return buffer_size;
}

// Relationships table functions
void odb_relationships_init(struct odb_relationships *table, size_t capacity,
                            void *memory) {
  table->items = (struct odb_relationship *)memory;
  table->count = 0;
  table->capacity = capacity;
  memset(table->items, 0, capacity * sizeof(struct odb_relationship));
}

void odb_relationships_insert(struct odb_relationships *table,
                              uint64_t source_id, uint64_t target_id,
                              const char *type) {
  if (table->count >= table->capacity)
    return;
  table->items[table->count].source_id = source_id;
  table->items[table->count].target_id = target_id;
  strncpy(table->items[table->count].type, type, ODB_MAX_KEY_LEN - 1);
  table->items[table->count].type[ODB_MAX_KEY_LEN - 1] = '\0';
  table->count++;
}

struct odb_relationship *
odb_relationships_lookup(struct odb_relationships *table, uint64_t source_id,
                         uint64_t target_id, const char *type) {
  for (size_t i = 0; i < table->count; i++) {
    if (table->items[i].source_id == source_id &&
        table->items[i].target_id == target_id &&
        strcmp(table->items[i].type, type) == 0) {
      return &table->items[i];
    }
  }
  return NULL;
}

void odb_relationships_delete(struct odb_relationships *table,
                              uint64_t source_id, uint64_t target_id,
                              const char *type) {
  for (size_t i = 0; i < table->count; i++) {
    if (table->items[i].source_id == source_id &&
        table->items[i].target_id == target_id &&
        strcmp(table->items[i].type, type) == 0) {
      table->items[i] = table->items[table->count - 1];
      table->count--;
      break;
    }
  }
}

size_t odb_relationships_serialize(struct odb_relationships *table,
                                   void *buffer, size_t buffer_size) {
  size_t required = table->count * sizeof(struct odb_relationship);
  if (buffer_size < required)
    return 0;
  memcpy(buffer, table->items, required);
  return required;
}

size_t odb_relationships_deserialize(struct odb_relationships *table,
                                     void *buffer, size_t buffer_size) {
  size_t count = buffer_size / sizeof(struct odb_relationship);
  if (count > table->capacity)
    return 0;
  memcpy(table->items, buffer, buffer_size);
  table->count = count;
  return buffer_size;
}

// Components table functions
void odb_components_init(struct odb_components *table, size_t capacity,
                         void *memory) {
  table->items = (struct odb_component *)memory;
  table->count = 0;
  table->capacity = capacity;
  memset(table->items, 0, capacity * sizeof(struct odb_component));
}

void odb_components_insert(struct odb_components *table, uint64_t object_id,
                           const char *type, const void *data,
                           size_t data_size) {
  if (table->count >= table->capacity || data_size > ODB_MAX_BLOB_SIZE)
    return;
  table->items[table->count].object_id = object_id;
  strncpy(table->items[table->count].type, type, ODB_MAX_KEY_LEN - 1);
  table->items[table->count].type[ODB_MAX_KEY_LEN - 1] = '\0';
  memcpy(table->items[table->count].data, data, data_size);
  table->items[table->count].data_size = data_size;
  table->count++;
}

struct odb_component *odb_components_lookup(struct odb_components *table,
                                            uint64_t object_id,
                                            const char *type) {
  for (size_t i = 0; i < table->count; i++) {
    if (table->items[i].object_id == object_id &&
        strcmp(table->items[i].type, type) == 0) {
      return &table->items[i];
    }
  }
  return NULL;
}

void odb_components_delete(struct odb_components *table, uint64_t object_id,
                           const char *type) {
  for (size_t i = 0; i < table->count; i++) {
    if (table->items[i].object_id == object_id &&
        strcmp(table->items[i].type, type) == 0) {
      table->items[i] = table->items[table->count - 1];
      table->count--;
      break;
    }
  }
}

size_t odb_components_serialize(struct odb_components *table, void *buffer,
                                size_t buffer_size) {
  size_t required = table->count * sizeof(struct odb_component);
  if (buffer_size < required)
    return 0;
  memcpy(buffer, table->items, required);
  return required;
}

size_t odb_components_deserialize(struct odb_components *table, void *buffer,
                                  size_t buffer_size) {
  size_t count = buffer_size / sizeof(struct odb_component);
  if (count > table->capacity)
    return 0;
  memcpy(table->items, buffer, buffer_size);
  table->count = count;
  return buffer_size;
}

// Example usage - main function

int main(int argc, char *argv[]) {
  (void)argc;
  (void)argv;

  printf("[INFO] Starting ODB example program\n");

  // Allocate memory (in practice, this could be mmap'd)
  printf("[INFO] Allocating memory for tables...\n");
  struct odb_object obj_mem[100];
  struct odb_claim claim_mem[100];
  struct odb_property prop_mem[100];
  struct odb_membership memb_mem[100];
  struct odb_relationship rel_mem[100];
  struct odb_component comp_mem[100];

  // Initialize tables
  printf("[INFO] Initializing tables...\n");
  struct odb_objects objects;
  struct odb_claims claims;
  struct odb_properties properties;
  struct odb_memberships memberships;
  struct odb_relationships relationships;
  struct odb_components components;

  odb_objects_init(&objects, 100, obj_mem);
  odb_claims_init(&claims, 100, claim_mem);
  odb_properties_init(&properties, 100, prop_mem);
  odb_memberships_init(&memberships, 100, memb_mem);
  odb_relationships_init(&relationships, 100, rel_mem);
  odb_components_init(&components, 100, comp_mem);

  // Create an object
  printf("[INFO] Inserting player object...\n");
  uint64_t player_id = odb_objects_insert(&objects);
  printf("[INFO] Created player object with ID: %llu\n",
         (unsigned long long)player_id);

  // Add claims
  printf("[INFO] Adding claim 'IsCharacter' to player...\n");
  odb_claims_insert(&claims, player_id, "IsCharacter");

  // Add properties
  printf("[INFO] Adding properties 'name' and 'health'...\n");
  odb_properties_insert(&properties, player_id, "name", "Player1");
  odb_properties_insert(&properties, player_id, "health", "100");

  // Add membership
  printf("[INFO] Adding membership 'PhysicsSimulation'...\n");
  odb_memberships_insert(&memberships, player_id, "PhysicsSimulation");

  // Create another object and relationship
  printf("[INFO] Inserting weapon object...\n");
  uint64_t weapon_id = odb_objects_insert(&objects);
  printf("[INFO] Created weapon object with ID: %llu\n",
         (unsigned long long)weapon_id);

  printf("[INFO] Adding relationship 'Wields' between player and weapon...\n");
  odb_relationships_insert(&relationships, player_id, weapon_id, "Wields");

  // Add component (example physics body)
  printf("[INFO] Adding component 'PhysicsBody' to player...\n");
  float physics_data[] = {0.0f, 0.0f, 0.0f};
  odb_components_insert(&components, player_id, "PhysicsBody", physics_data,
                        sizeof(physics_data));

  // Lookup example
  printf("[INFO] Looking up property 'health'...\n");
  struct odb_property *health =
      odb_properties_lookup(&properties, player_id, "health");
  if (health) {
    printf("[INFO] Found health property: %s\n", health->value);
  } else {
    printf("[WARN] Health property not found.\n");
  }

  // Serialize example
  printf("[INFO] Serializing objects...\n");
  uint8_t buffer[1024];
  size_t serialized_size =
      odb_objects_serialize(&objects, buffer, sizeof(buffer));
  printf("[INFO] Serialized %zu bytes.\n", serialized_size);

  // Deserialize example
  printf("[INFO] Deserializing into a new objects table...\n");
  struct odb_objects new_objects;
  odb_objects_init(&new_objects, 100, obj_mem);
  odb_objects_deserialize(&new_objects, buffer, serialized_size);
  printf("[INFO] Deserialization complete.\n");

  printf("[INFO] Program complete.\n");
  return 0;
}
