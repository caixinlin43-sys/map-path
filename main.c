/* 簡易地圖／路徑系統
 * Graph（相鄰串列）：地點與道路   Linear Search：找地點
 * Queue + BFS：經過路段最少的路徑  Stack：倒轉 BFS 路徑
 * DFS（遞迴）：找出任一條路徑
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#ifdef _WIN32
#include <windows.h>
#endif

#define N 8

static const char *name[N] = {
    "火車站 station", "圖書館 library", "公園 park",   "學校 school",
    "醫院 hospital",  "超市 market",    "夜市 night",  "體育館 gym"
};

typedef struct Edge {            /* 相鄰串列節點 */
    int to;
    struct Edge *next;
} Edge;

static Edge *graph[N];

static void addEdge(int from, int to) {
    Edge *e = malloc(sizeof *e);
    if (!e) { puts("記憶體不足"); exit(1); }
    e->to = to;
    e->next = graph[from];
    graph[from] = e;
}

static int connected(int a, int b) {
    for (Edge *e = graph[a]; e; e = e->next)
        if (e->to == b) return 1;
    return 0;
}

static void addRoad(int a, int b) {      /* 雙向道路 */
    addEdge(a, b);
    addEdge(b, a);
}

static void freeGraph(void) {
    for (int i = 0; i < N; i++)
        while (graph[i]) {
            Edge *e = graph[i];
            graph[i] = e->next;
            free(e);
        }
}

static void readLine(const char *prompt, char *buf, int size) {
    printf("%s", prompt);
    fflush(stdout);
    if (!fgets(buf, size, stdin)) exit(0);
    if (!strchr(buf, '\n')) {
        int c;
        while ((c = getchar()) != '\n' && c != EOF) {}
    }
    buf[strcspn(buf, "\r\n")] = '\0';
}

static int readInt(const char *prompt, int min, int max) {
    char buf[32], extra;
    int v;
    for (;;) {
        readLine(prompt, buf, sizeof buf);
        if (sscanf(buf, "%d %c", &v, &extra) == 1 && v >= min && v <= max)
            return v;
        printf("請輸入 %d 到 %d 的整數\n", min, max);
    }
}

static void showMap(void) {
    for (int i = 0; i < N; i++) {
        printf("%d. %s ->", i + 1, name[i]);
        for (Edge *e = graph[i]; e; e = e->next)
            printf("  %d.%s", e->to + 1, name[e->to]);
        puts("");
    }
}

static void search(void) {
    char key[50];
    int found = 0;
    readLine("地點關鍵字（如 park）：", key, sizeof key);
    if (key[0] == '\0') { puts("未輸入關鍵字"); return; }
    for (int i = 0; i < N; i++)
        if (strstr(name[i], key)) {
            printf("%d. %s\n", i + 1, name[i]);
            found = 1;
        }
    if (!found) puts("找不到地點");
}

static void bfs(int start, int goal) {
    int queue[N], front = 0, rear = 0;   /* 每個點最多進佇列一次 */
    int parent[N], visited[N] = {0};
    queue[rear++] = start;
    visited[start] = 1;
    parent[start] = -1;
    while (front < rear) {
        int v = queue[front++];
        if (v == goal) break;
        for (Edge *e = graph[v]; e; e = e->next)
            if (!visited[e->to]) {
                visited[e->to] = 1;
                parent[e->to] = v;
                queue[rear++] = e->to;
            }
    }
    if (!visited[goal]) { puts("兩地之間沒有路"); return; }

    int stack[N], top = 0;
    for (int v = goal; v != -1; v = parent[v]) stack[top++] = v;
    int roads = top - 1;
    printf("BFS 最少路段（%d 段）：", roads);
    while (top > 0) {
        printf("%s", name[stack[--top]]);
        if (top > 0) printf(" -> ");
    }
    puts("");
}

static int dfs(int v, int goal, int visited[], int path[], int len) {
    visited[v] = 1;
    path[len++] = v;
    if (v == goal) {
        printf("DFS 找到的路徑（%d 段）：", len - 1);
        for (int i = 0; i < len; i++)
            printf("%s%s", i ? " -> " : "", name[path[i]]);
        puts("");
        return 1;
    }
    for (Edge *e = graph[v]; e; e = e->next)
        if (!visited[e->to] && dfs(e->to, goal, visited, path, len))
            return 1;
    return 0;
}

int main(void) {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
#endif
    atexit(freeGraph);
    int roads[][2] = {{0,1},{0,2},{1,3},{2,3},{2,5},{3,4},{4,6},{5,6}};
    for (size_t i = 0; i < sizeof roads / sizeof roads[0]; i++)
        addRoad(roads[i][0], roads[i][1]);
    /* 體育館一開始沒有道路，可用功能 5 新增 */

    for (;;) {
        puts("\n=== 地圖／路徑系統 ===");
        puts("1.顯示地圖 2.搜尋地點 3.最少路段(BFS) 4.任一路徑(DFS) 5.新增道路 0.離開");
        int c = readInt("請選擇：", 0, 5);
        if (c == 0) return 0;
        if (c == 1) { showMap(); continue; }
        if (c == 2) { search(); continue; }

        int a = readInt("起點編號：", 1, N) - 1;
        int b = readInt("終點編號：", 1, N) - 1;
        if (c == 3) {
            bfs(a, b);
        } else if (c == 4) {
            int visited[N] = {0}, path[N];
            if (!dfs(a, b, visited, path, 0)) puts("兩地之間沒有路");
        } else if (a == b || connected(a, b)) {
            puts("起終點相同或道路已存在");
        } else {
            addRoad(a, b);
            puts("新增成功");
        }
    }
}
