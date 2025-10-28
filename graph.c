#include "graph.h"
#include <ctype.h>
#include <stdlib.h>

link new_node(vertex w, link next) {
  link a = malloc(sizeof(struct node));
  a->w = w;
  a->next = next;
  return a;
}

Graph graph_init(int V) {
  Graph G = malloc(sizeof *G);
  G->V = V;
  G->A = 0;
  G->adj = malloc(V * sizeof(link));
  for (vertex v = 0; v < V; ++v)
    G->adj[v] = NULL;
  return G;
}

void graph_insert_arc(Graph G, vertex v, vertex w) {
  for (link a = G->adj[v]; a != NULL; a = a->next)
    if (a->w == w)
      return;
  G->adj[v] = new_node(w, G->adj[v]);
  G->A++;
}

int is_isolated(Graph G, vertex v) {
  if (G->adj[v] != NULL)
    return 0;

  for (vertex u = 0; u < G->V; ++u) {
    for (link a = G->adj[u]; a != NULL; a = a->next) {
      if (a->w == v)
        return 0;
    }
  }

  return 1;
}

int graph_outdeg(Graph G, vertex v) {
  int c = 0;
  for (link a = G->adj[v]; a != NULL; a = a->next)
    ++c;
  return c;
}

int graph_indeg(Graph G, vertex v) {
  int c = 0;
  for (vertex u = 0; u < G->V; ++u) {
    for (link a = G->adj[v]; a != NULL; a = a->next) {
      if (a->w == v)
        ++c;
    }
  }
  return c;
}

int is_adjacent(Graph G, vertex v, vertex w) {
  for (link a = G->adj[v]; a != NULL; a = a->next)
    if (a->w == w)
      return 1;

  for (link a = G->adj[w]; a != NULL; a = a->next)
    if (a->w == v)
      return 1;

  return 0;
}

void graph_show(Graph G) {
  for (vertex v = 0; v < G->V; ++v) {
    printf("%d:", v);
    for (link a = G->adj[v]; a != NULL; a = a->next)
      printf(" %d", a->w);
    printf("\n");
  }
}

void graph_destroy(Graph G) {
  if (G == NULL)
    return;

  for (vertex v = 0; v < G->V; ++v) {
    link a = G->adj[v];
    while (a != NULL) {
      link temp = a;
      a = a->next;
      free(temp);
    }
  }

  free(G->adj);
  free(G);
}

void graph_remove_arc(Graph G, vertex v, vertex w) {
  if (G == NULL)
    return;

  link prev = NULL;
  link curr = G->adj[v];

  while (curr != NULL) {
    if (curr->w == w) {
      if (prev == NULL)
        G->adj[v] = curr->next; // primero
      else
        prev->next = curr->next; // medio o final

      free(curr);
      G->A--;
      return;
    }
    prev = curr;
    curr = curr->next;
  }
}

int graph_undir(Graph G) {
  for (vertex v = 0; v < G->V; ++v) {
    for (link a = G->adj[v]; a != NULL; a = a->next) {
      vertex w = a->w;
      int found = 0;

      // existe w -> v?
      for (link b = G->adj[w]; b != NULL; b = b->next) {
        if (b->w == v) {
          found = 1;
          break;
        }
      }

      if (!found)
        return 0; // falta el arco opuesto no es dirigido
    }
  }
  return 1; // todos los arcos tienen su opuesto
}

static int cnt;
static int *pre;

static void printIndent(int depth) {
  for (int i = 0; i < depth; i++)
    printf("    ");
}

static void dfsR(Graph G, vertex v, int depth) {
  printIndent(depth);
  printf("%d dfsR(G,%d)\n", v, v);
  pre[v] = cnt++;

  for (link a = G->adj[v]; a != NULL; a = a->next) {
    vertex w = a->w;
    printIndent(depth + 1);
    printf("%d-%d", v, w);
    if (pre[w] == -1) {
      printf(" dfsR(G,%d)\n", w);
      dfsR(G, w, depth + 1);
    } else {
      printf("\n");
    }
  }

  printIndent(depth);
  printf("%d\n", v);
}

void graph_dfs(Graph G) {
  cnt = 0;
  pre = malloc(G->V * sizeof(int));
  for (vertex v = 0; v < G->V; ++v)
    pre[v] = -1;

  for (vertex v = 0; v < G->V; ++v)
    if (pre[v] == -1)
      dfsR(G, v, 0);

  free(pre);
}

Graph graph_read_from_file(const char *filename) {
  FILE *fp = fopen(filename, "r");
  if (!fp) {
    fprintf(stderr, "error: no se pudo abrir el archivo '%s'\n", filename);
    exit(1);
  }

  int V;
  if (fscanf(fp, "%d", &V) != 1 || V <= 0) {
    fprintf(stderr, "error: formato de archivo invalido\n");
    fclose(fp);
    exit(1);
  }

  // Consumir el salto de linea pendiente despues del numero de vertices
  int c;
  while ((c = fgetc(fp)) != '\n' && c != EOF)
    ;

  Graph G = graph_init(V);
  int id, w;
  char line[256];

  for (int v = 0; v < V; v++) {
    if (!fgets(line, sizeof(line), fp)) {
      fprintf(stderr, "error: faltan vertices en el archivo (esperaba %d)\n",
              V);
      graph_destroy(G);
      fclose(fp);
      exit(1);
    }

    // Saltar lineas vacias si las hay
    if (line[0] == '\n' || line[0] == '\0') {
      v--;
      continue;
    }

    char *ptr = line;
    if (sscanf(ptr, "%d", &id) != 1 || id != v) {
      fprintf(stderr, "error: se esperaba el vertice %d en la linea %d\n", v,
              v + 2);
      graph_destroy(G);
      fclose(fp);
      exit(1);
    }

    // Avanzar puntero despues del id
    while (*ptr && !isspace(*ptr))
      ptr++;
    while (isspace(*ptr))
      ptr++;

    // Leer vecinos si los hay
    int vecinos[100];
    int n = 0;
    while (sscanf(ptr, "%d", &w) == 1) {
      vecinos[n++] = w;
      while (*ptr && !isspace(*ptr))
        ptr++;
      while (isspace(*ptr))
        ptr++;
    }
    // Insertar en orden inverso
    for (int i = n - 1; i >= 0; i--)
      graph_insert_arc(G, v, vecinos[i]);
  }

  fclose(fp);
  return G;
}

// DFS ITERATIVA
#define MAXV 1000

static int pre_iter[MAXV];
static int cnt_iter;

static vertex stack[MAXV];
static int top = -1;

static void STACKinit(void) {
  top = -1;
}

static int STACKempty(void) {
  return top == -1;
}

static void STACKpush(vertex v) {
  stack[++top] = v;
}

static vertex STACKpop(void) {
  return stack[top--];
}

void graph_dfs_iter(Graph G) {
  STACKinit();
  cnt_iter = 0;
  for (int v = 0; v < G->V; v++)
    pre_iter[v] = -1;

  for (vertex s = 0; s < G->V; s++) {
    if (pre_iter[s] == -1) {
      printf("%d dfsIter(G,%d)\n", s, s);
      STACKpush(s);

      while (!STACKempty()) {
        vertex v = STACKpop();

        if (pre_iter[v] == -1) {
          pre_iter[v] = cnt_iter++;
        }

        // Recorremos vecinos (como DFS recursiva)
        for (link a = G->adj[v]; a != NULL; a = a->next) {
          vertex w = a->w;
          printf("%d-%d", v, w);
          if (pre_iter[w] == -1) {
            printf(" dfsIter(G,%d)\n", w);
            STACKpush(w);
          } else {
            printf("\n");
          }
        }

        printf("%d\n", v);
      }
    }
  }
}
