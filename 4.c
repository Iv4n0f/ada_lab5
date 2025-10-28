#include <stdio.h>
#include "graph.h"

int main(void) {
  Graph G = graph_init(10);

  int edges[][2] = {
    {3,7}, {1,4}, {7,8}, {0,5}, {5,2},
    {3,8}, {2,9}, {0,6}, {4,9}, {2,6}, {6,4}
  };
  int E = sizeof(edges)/sizeof(edges[0]);

  for (int i = 0; i < E; i++) {
    int v = edges[i][0], w = edges[i][1];
    graph_insert_arc(G, v, w);
    graph_insert_arc(G, w, v);
  }

  printf("Lista de adyacencia:\n");
  graph_show(G);
  printf("\nRastreo DFS:\n");
  graph_dfs(G);

  graph_destroy(G);
  return 0;
}
