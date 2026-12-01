#include <stdio.h>
#include <stdlib.h>
#include "counter.h"

Counter* create_counter(){
  return malloc(sizeof(Counter));
}

void destroy_counter(Counter* counter){
  if(counter == NULL){
    return;
  }

  if(counter->buckets == NULL){
    free(counter);
    return;
  }

  struct bucket* current_bucket_ptr = counter->buckets;
  while(current_bucket_ptr != NULL){
    struct bucket* to_free = current_bucket_ptr;
    current_bucket_ptr = current_bucket_ptr->next;
    free(to_free);
  }

  free(counter);
}

void add_to_counter(Counter* counter, int label){
  // if new counter, initialize the first bucket
  if(counter->buckets == NULL){
    struct bucket* new_bucket = malloc(sizeof(struct bucket));
    new_bucket->label = label;
    new_bucket->count = 1;
    new_bucket->next = NULL;
    counter->buckets = new_bucket;
    return;
  }

  // iterate buckets to see if we already have one with this label
  struct bucket* current_bucket_ptr = counter->buckets;

  while(current_bucket_ptr != NULL){
    // we found the right bucket;
    if(current_bucket_ptr->label == label){
      current_bucket_ptr->count++;
      return;
    }
    current_bucket_ptr = current_bucket_ptr->next;
  }

  // no existing bucket found. make one
  struct bucket* new_bucket = malloc(sizeof(struct bucket));
  new_bucket->label = label;
  new_bucket->count = 1;
  // make this bucket the new linked list HEAD
  new_bucket->next = counter->buckets;
  counter->buckets = new_bucket;
}

void print_counter(Counter* counter){
  if(counter == NULL || counter->buckets == NULL){
    return;
  }

  struct bucket* current_bucket_ptr = counter->buckets;
  while(current_bucket_ptr != NULL){
    printf("(label: %d, count %d)\n", current_bucket_ptr->label, current_bucket_ptr->count);
    current_bucket_ptr = current_bucket_ptr->next;
  }
}

// basic bubble sort
void sort_counter(Counter* counter, int asc){
  if(counter == NULL || counter->buckets == NULL){
    return;
  }

  struct bucket* bucket_a = counter->buckets;
  struct bucket* bucket_b = bucket_a->next;
  if(bucket_b == NULL){
    // one bucket is already sorted
    return;
  }
  int made_changes = 1;

  // until we completed a loop that made no changes
  while(made_changes != 0){
    made_changes = 0;

    // single scrub through
    while(bucket_b != NULL){
      int swap = 0;
      // ascending order and "a" is higher than "b"
      if(asc && (bucket_a->count > bucket_b->count)){
        swap = 1;
      }
      // descending order and "b" is higher than "a"
      if(!asc && (bucket_b->count > bucket_a->count)){
        swap = 1;
      }

      if(swap){
        // instead of pointer swapping, lets just swap the bucket name and contents
        // means no holding a reference to the bucket that points at bucket_a
        int a_label = bucket_a->label;
        int a_count = bucket_a->count;
        int b_label = bucket_b->label;
        int b_count = bucket_b->count;
        bucket_a->count = b_count;
        bucket_a->label = b_label;
        bucket_b->count = a_count;
        bucket_b->label = a_label;

        made_changes = 1;
      }

      bucket_a = bucket_b;
      bucket_b = bucket_a->next;
    }

    // reset the pointers to the start before the next scrub
    bucket_a = counter->buckets;
    bucket_b = bucket_a->next;
  }
}