struct bucket {
  int label;
  int count;
  struct bucket* next;
};

typedef struct {
  struct bucket* buckets;
} Counter;

Counter* create_counter();

void destroy_counter(Counter* counter);

void add_to_counter(Counter* counter, int label);

void print_counter(Counter* counter);

void sort_counter(Counter* counter, int asc);
