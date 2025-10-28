#include <stdio.h>
#include "graph.h"

int main(void) {
  Graph G = graph_init(12);

  graph_insert_arc(G, 0, 4);
  graph_insert_arc(G, 0, 1);

  graph_insert_arc(G, 1, 5);
  graph_insert_arc(G, 1, 2);

  graph_insert_arc(G, 2, 3);

  graph_insert_arc(G, 3, 7);

  graph_insert_arc(G, 4, 8);

  graph_insert_arc(G, 5, 4);

  graph_insert_arc(G, 6, 2);
  graph_insert_arc(G, 6, 10);
  graph_insert_arc(G, 6, 5);

  graph_insert_arc(G, 7, 6);
  graph_insert_arc(G, 7, 11);

  graph_insert_arc(G, 8, 9);

  graph_insert_arc(G, 9, 8);
  graph_insert_arc(G, 9, 5);

  graph_insert_arc(G, 10, 9);

  graph_insert_arc(G, 11, 10);

  printf("Lista de adyacencia:\n");
  graph_show(G);
  printf("\nRastreo DFS:\n");
  graph_dfs(G);

  graph_destroy(G);
  return 0;
}
