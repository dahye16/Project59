#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <time.h>

#define N 100
#define SPARSE_M 100
#define DENSE_M 4000

#define NUM_ADJ_CHECKS 1000
#define NUM_INSERT_DELETE_OPS 500
#define NUM_NEIGHBOR_LISTS 200

static unsigned long long cmp_count;

static void reset_cmp() { cmp_count = 0; }
static int rnd_node() { return rand() % N; }

// ---------------- 인접행렬 ----------------
typedef struct {
    uint8_t* mat;
    size_t bytes_used;
} AdjMatrix;

AdjMatrix* am_create() {
    AdjMatrix* g = malloc(sizeof(AdjMatrix));
    g->mat = calloc((size_t)N * N, sizeof(uint8_t));
    g->bytes_used = sizeof(AdjMatrix) + (size_t)N * N * sizeof(uint8_t);
    return g;
}
void am_destroy(AdjMatrix* g) {
    free(g->mat);
    free(g);
}
void am_insert(AdjMatrix* g, int u, int v) {
    cmp_count++;
    if (!g->mat[u * N + v]) g->mat[u * N + v] = 1;
}
void am_delete(AdjMatrix* g, int u, int v) {
    cmp_count++;
    if (g->mat[u * N + v]) g->mat[u * N + v] = 0;
}
int am_has_edge(AdjMatrix* g, int u, int v) {
    cmp_count++;
    return g->mat[u * N + v];
}
void am_print_neighbors(AdjMatrix* g, int u) {
    for (int v = 0; v < N; v++) {
        cmp_count++;
        if (g->mat[u * N + v]) { /* do nothing */ }
    }
}
void populate_matrix_random(AdjMatrix* g, int M) {
    int inserted = 0;
    while (inserted < M) {
        int u = rnd_node(), v = rnd_node();
        if (u == v) continue;
        if (g->mat[u * N + v]) continue;
        am_insert(g, u, v);
        inserted++;
    }
}

// ---------------- 인접리스트 ----------------
typedef struct AdjNode {
    int v;
    struct AdjNode* next;
} AdjNode;

typedef struct {
    AdjNode** heads;
    size_t bytes_used;
    size_t node_count;
} AdjList;

AdjList* al_create() {
    AdjList* g = malloc(sizeof(AdjList));
    g->heads = calloc(N, sizeof(AdjNode*));
    g->bytes_used = sizeof(AdjList) + (size_t)N * sizeof(AdjNode*);
    g->node_count = 0;
    return g;
}
void al_destroy(AdjList* g) {
    for (int i = 0; i < N; i++) {
        AdjNode* p = g->heads[i];
        while (p) {
            AdjNode* tmp = p->next;
            free(p);
            p = tmp;
        }
    }
    free(g->heads);
    free(g);
}
void al_insert(AdjList* g, int u, int v) {
    AdjNode* p = g->heads[u];
    while (p) {
        cmp_count++;
        if (p->v == v) return;
        p = p->next;
    }
    AdjNode* node = malloc(sizeof(AdjNode));
    node->v = v;
    node->next = g->heads[u];
    g->heads[u] = node;
    g->bytes_used += sizeof(AdjNode);
    g->node_count++;
}
void al_delete(AdjList* g, int u, int v) {
    AdjNode* p = g->heads[u], * prev = NULL;
    while (p) {
        cmp_count++;
        if (p->v == v) {
            if (prev) prev->next = p->next;
            else g->heads[u] = p->next;
            free(p);
            g->bytes_used -= sizeof(AdjNode);
            g->node_count--;
            return;
        }
        prev = p;
        p = p->next;
    }
}
int al_has_edge(AdjList* g, int u, int v) {
    AdjNode* p = g->heads[u];
    while (p) {
        cmp_count++;
        if (p->v == v) return 1;
        p = p->next;
    }
    return 0;
}
void al_print_neighbors(AdjList* g, int u) {
    AdjNode* p = g->heads[u];
    while (p) {
        cmp_count++;
        p = p->next;
    }
}
void populate_list_random(AdjList* g, int M) {
    int inserted = 0;
    while (inserted < M) {
        int u = rnd_node(), v = rnd_node();
        if (u == v) continue;
        AdjNode* p = g->heads[u];
        int dup = 0;
        while (p) {
            if (p->v == v) { dup = 1; break; }
            p = p->next;
        }
        if (dup) continue;
        al_insert(g, u, v);
        inserted++;
    }
}

// ---------------- 테스트 케이스 ----------------
void case_matrix(const char* name, int case_no, int M) {
    AdjMatrix* g = am_create();
    populate_matrix_random(g, M);

    reset_cmp();
    for (int i = 0; i < NUM_INSERT_DELETE_OPS; i++) {
        int u = rnd_node(), v = rnd_node();
        if (rand() % 2) am_insert(g, u, v);
        else am_delete(g, u, v);
    }
    unsigned long long cmp_insdel = cmp_count;

    reset_cmp();
    for (int i = 0; i < NUM_ADJ_CHECKS; i++) {
        int u = rnd_node(), v = rnd_node();
        am_has_edge(g, u, v);
    }
    unsigned long long cmp_check = cmp_count;

    reset_cmp();
    for (int i = 0; i < NUM_NEIGHBOR_LISTS; i++) {
        int u = rnd_node();
        am_print_neighbors(g, u);
    }
    unsigned long long cmp_list = cmp_count;

    printf("케이스 %d (%s)\n", case_no, name);
    printf("메모리 %zu Bytes\n", g->bytes_used);
    printf("간선 삽입/삭제 비교 %llu회\n", cmp_insdel);
    printf("두 정점의 연결 확인 비교 %llu회\n", cmp_check);
    printf("한 노드의 인접 노드 출력 비교 %llu회\n\n", cmp_list);

    am_destroy(g);
}

void case_list(const char* name, int case_no, int M) {
    AdjList* g = al_create();
    populate_list_random(g, M);

    reset_cmp();
    for (int i = 0; i < NUM_INSERT_DELETE_OPS; i++) {
        int u = rnd_node(), v = rnd_node();
        if (rand() % 2) al_insert(g, u, v);
        else al_delete(g, u, v);
    }
    unsigned long long cmp_insdel = cmp_count;

    reset_cmp();
    for (int i = 0; i < NUM_ADJ_CHECKS; i++) {
        int u = rnd_node(), v = rnd_node();
        al_has_edge(g, u, v);
    }
    unsigned long long cmp_check = cmp_count;

    reset_cmp();
    for (int i = 0; i < NUM_NEIGHBOR_LISTS; i++) {
        int u = rnd_node();
        al_print_neighbors(g, u);
    }
    unsigned long long cmp_list = cmp_count;

    printf("케이스 %d (%s)\n", case_no, name);
    printf("메모리 %zu Bytes\n", g->bytes_used);
    printf("간선 삽입/삭제 비교 %llu회\n", cmp_insdel);
    printf("두 정점의 연결 확인 비교 %llu회\n", cmp_check);
    printf("한 노드의 인접 노드 출력 비교 %llu회\n\n", cmp_list);

    al_destroy(g);
}

int main() {
    srand((unsigned)time(NULL));

    case_matrix("희소그래프-인접행렬", 1, SPARSE_M);
    case_list("희소그래프-인접리스트", 2, SPARSE_M);
    case_matrix("밀집그래프-인접행렬", 3, DENSE_M);
    case_list("밀집그래프-인접리스트", 4, DENSE_M);

    return 0;
}
