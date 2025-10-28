#include <stdio.h>
#include "graph.h"

int main(void) {
  printf("caso 1: sin aristas\n");
  Graph G1 = graph_init(4); // 4 vertices, 0 aristas
  graph_show(G1);
  printf("\nDFS:\n");
  graph_dfs(G1);
  graph_destroy(G1);

  printf("\ncaso 2: un solo vertice\n");
  Graph G2 = graph_init(1); // 1 vertice
  graph_show(G2);
  printf("\nDFS:\n");
  graph_dfs(G2);
  graph_destroy(G2);

  return 0;
}
