/*
 * Copyright 2008 VMware, Inc.
 * All Rights Reserved.
 *
 * Permission is hereby granted, free of charge, to any person obtaining a
 * copy of this software and associated documentation files (the
 * "Software"), to deal in the Software without restriction, including
 * without limitation the rights to use, copy, modify, merge, publish,
 * distribute, sub license, and/or sell copies of the Software, and to
 * permit persons to whom the Software is furnished to do so, subject to
 * the following conditions:
 *
 * The above copyright notice and this permission notice (including the
 * next paragraph) shall be included in all copies or substantial portions
 * of the Software.
 *
 * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS
 * OR IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF
 * MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE AND NON-INFRINGEMENT.
 * IN NO EVENT SHALL VMWARE AND/OR ITS SUPPLIERS BE LIABLE FOR
 * ANY CLAIM, DAMAGES OR OTHER LIABILITY, WHETHER IN AN ACTION OF
 * CONTRACT, TORT OR OTHERWISE, ARISING FROM, OUT OF OR IN CONNECTION WITH
 * THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE SOFTWARE.
 *
 **************************************************************************/

/**
 * @file
 * General purpose hash table implementation.
 *
 * Self-contained open-addressing table.  virglrenderer and Mesa are both
 * linked into this driver and each brings its own hash table with a different
 * struct layout, so this file must not depend on either: any accessor paired
 * with the wrong creator walks off the end of the other one's storage.
 *
 * @author José Fonseca <jfonseca@vmware.com>
 */

#include <assert.h>
#include <stdlib.h>
#include <string.h>

#include "pipe/p_compiler.h"
#include "util/u_pointer.h"
#include "util/u_hash_table.h"

#define VIRGL_HT_INITIAL_CAPACITY 16
#define VIRGL_HT_LOAD_NUM 3
#define VIRGL_HT_LOAD_DEN 4

struct virgl_ht_entry {
   void *key;
   void *value;
};

struct util_hash_table
{
   struct virgl_ht_entry *entries;
   unsigned capacity;
   unsigned count;

   uint32_t (*hash)(const void *key);
   bool (*equal)(const void *key1, const void *key2);

   /** free value */
   void (*destroy)(void *value);
};

static void
virgl_ht_insert_entry(struct util_hash_table *ht,
                      struct virgl_ht_entry *entries,
                      unsigned capacity,
                      void *key,
                      void *value)
{
   unsigned i = ht->hash(key) & (capacity - 1);

   while (entries[i].key)
      i = (i + 1) & (capacity - 1);

   entries[i].key = key;
   entries[i].value = value;
}

static bool
virgl_ht_grow(struct util_hash_table *ht)
{
   const unsigned new_capacity = ht->capacity * 2;
   struct virgl_ht_entry *new_entries =
      calloc(new_capacity, sizeof(*new_entries));

   if (!new_entries)
      return false;

   for (unsigned i = 0; i < ht->capacity; i++) {
      if (ht->entries[i].key)
         virgl_ht_insert_entry(ht, new_entries, new_capacity,
                               ht->entries[i].key, ht->entries[i].value);
   }

   free(ht->entries);
   ht->entries = new_entries;
   ht->capacity = new_capacity;

   return true;
}

struct util_hash_table *
virgl_hash_table_create(uint32_t (*hash)(const void *key),
                        bool (*equal)(const void *key1, const void *key2),
                        void (*destroy)(void *value))
{
   struct util_hash_table *ht;

   if (!hash || !equal)
      return NULL;

   ht = calloc(1, sizeof(*ht));
   if (!ht)
      return NULL;

   ht->entries = calloc(VIRGL_HT_INITIAL_CAPACITY, sizeof(*ht->entries));
   if (!ht->entries) {
      free(ht);
      return NULL;
   }

   ht->capacity = VIRGL_HT_INITIAL_CAPACITY;
   ht->hash = hash;
   ht->equal = equal;
   ht->destroy = destroy;

   return ht;
}

enum pipe_error
virgl_hash_table_set(struct util_hash_table *ht,
                     void *key,
                     void *value)
{
   assert(ht);
   if (!ht)
      return PIPE_ERROR_BAD_INPUT;

   if (!key)
      return PIPE_ERROR_BAD_INPUT;

   unsigned i = ht->hash(key) & (ht->capacity - 1);

   while (ht->entries[i].key) {
      if (ht->equal(ht->entries[i].key, key)) {
         if (ht->destroy)
            ht->destroy(ht->entries[i].value);
         ht->entries[i].value = value;
         return PIPE_OK;
      }
      i = (i + 1) & (ht->capacity - 1);
   }

   if ((ht->count + 1) * VIRGL_HT_LOAD_DEN >
       ht->capacity * VIRGL_HT_LOAD_NUM) {
      if (!virgl_ht_grow(ht))
         return PIPE_ERROR_OUT_OF_MEMORY;
   }

   virgl_ht_insert_entry(ht, ht->entries, ht->capacity, key, value);
   ht->count++;

   return PIPE_OK;
}


void *
virgl_hash_table_get(struct util_hash_table *ht,
                     void *key)
{
   assert(ht);
   if (!ht)
      return NULL;

   if (!key)
      return NULL;

   unsigned i = ht->hash(key) & (ht->capacity - 1);
   const unsigned start = i;

   while (ht->entries[i].key) {
      if (ht->equal(ht->entries[i].key, key))
         return ht->entries[i].value;

      i = (i + 1) & (ht->capacity - 1);
      if (i == start)
         break;
   }

   return NULL;
}


void
virgl_hash_table_remove(struct util_hash_table *ht,
                        void *key)
{
   assert(ht);
   if (!ht)
      return;

   if (!key)
      return;

   unsigned i = ht->hash(key) & (ht->capacity - 1);
   const unsigned start = i;

   while (ht->entries[i].key) {
      if (ht->equal(ht->entries[i].key, key))
         break;

      i = (i + 1) & (ht->capacity - 1);
      if (i == start)
         return;
   }

   if (!ht->entries[i].key)
      return;

   if (ht->destroy)
      ht->destroy(ht->entries[i].value);

   /* Backward-shift deletion keeps probe sequences intact without tombstones. */
   unsigned j = i;
   while (1) {
      ht->entries[i].key = NULL;
      ht->entries[i].value = NULL;
      ht->count--;

      unsigned k = (j + 1) & (ht->capacity - 1);
      if (!ht->entries[k].key)
         return;

      const unsigned ideal = ht->hash(ht->entries[k].key) & (ht->capacity - 1);

      /* Move entry k into the hole at j unless its ideal slot lies in the
       * cyclic interval (j, k].
       */
      const bool stays =
         (j <= k) ? (j < ideal && ideal <= k) : (j < ideal || ideal <= k);

      if (stays)
         return;

      ht->entries[j] = ht->entries[k];
      j = k;
   }
}


void
virgl_hash_table_clear(struct util_hash_table *ht)
{
   assert(ht);
   if (!ht)
      return;

   if (ht->destroy) {
      for (unsigned i = 0; i < ht->capacity; i++) {
         if (ht->entries[i].key)
            ht->destroy(ht->entries[i].value);
      }
   }

   memset(ht->entries, 0, ht->capacity * sizeof(*ht->entries));
   ht->count = 0;
}


enum pipe_error
virgl_hash_table_foreach(struct util_hash_table *ht,
                         enum pipe_error (*callback)
                         (void *key, void *value, void *data),
                         void *data)
{
   assert(ht);
   if (!ht)
      return PIPE_ERROR_BAD_INPUT;

   for (unsigned i = 0; i < ht->capacity; i++) {
      if (!ht->entries[i].key)
         continue;

      enum pipe_error result = callback(ht->entries[i].key,
                                        ht->entries[i].value, data);
      if (result != PIPE_OK)
         return result;
   }

   return PIPE_OK;
}


void
virgl_hash_table_destroy(struct util_hash_table *ht)
{
   assert(ht);
   if (!ht)
      return;

   virgl_hash_table_clear(ht);
   free(ht->entries);
   free(ht);
}
