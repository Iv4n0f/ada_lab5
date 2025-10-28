#include <stdio.h>
#include "graph.h"

int main(void) {
  Graph G = graph_read_from_file("5.graph");

  printf("Lista de adyacencia:\n");
  graph_show(G);

  printf("\nRecorrido DFS con seguimiento:\n");
  graph_dfs(G);

  graph_destroy(G);
  return 0;
}
