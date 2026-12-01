#include <stdio.h>
#include <stdlib.h>

#include "counter.h"

int part_one(Counter* c){
  // sort largest dirst
  sort_counter(c, 0);
  struct bucket* first = c->buckets;
  struct bucket* second = first->next;
  struct bucket* third = second->next;

  return first->label * second->label * third->label;
}

int part_two(Counter* c){
  // sort smallest dirst
  sort_counter(c, 1);
  struct bucket* first = c->buckets;
  struct bucket* second = first->next;
  struct bucket* third = second->next;

  return first->label * second->label * third->label;
}

int main(int argc, char* argv[]){
  char buff[5];
  Counter* c = create_counter();

  while (fgets(buff, sizeof buff, stdin) != NULL){
    int parsed = atoi(buff);
    add_to_counter(c, parsed);
  } 

  printf("Part 1: %d\n", part_one(c));
  printf("Part 2: %d\n", part_two(c));
  
  destroy_counter(c);
}