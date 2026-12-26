#include <stdio.h>
#include <stdlib.h>

#define MAXVEX 100
#define INF 9999

// 定义一个图的数据结构，使用邻接矩阵表示法
typedef struct {
    int vertex[MAXVEX];// 存储图中的顶点
    int arc[MAXVEX][MAXVEX];// 存储图中顶点之间的关系（边或弧）
    int numVertexes, numEdges; // 分别存储图中的顶点数和边数
} MGraph;

// 定义边或弧的数据结构
typedef struct ArcNode{
    int adjvex;// 该边或弧所指向的顶点的位置
    int weight;// 该边或弧的权重
    struct ArcNode *next;// 指向下一个边或弧的指针
} ArcNode;

// 定义顶点的数据结构
typedef struct VNode{
    int vertex;// 顶点信息
    ArcNode *firstarc;// 指向第一条依附该顶点的边或弧的指针
} VNode, AdjList[MAXVEX];// AdjList是一个数组，存储了所有的顶点

// 定义一个图的数据结构，使用邻接表表示法
typedef struct{
    AdjList adjList;// 邻接表，每个元素是一个VNode结构
    int numVertexes, numEdges;// 分别存储图中的顶点数和边数
} ALGraph;

int LocateVex(ALGraph *G, int v);//获取顶点在邻接表中的位置
void CreateALGraph(ALGraph *G);//邻接表初始化
void PrintALGraph(ALGraph *G);//输出邻接表
void CreateMGraph(MGraph *G);//邻接矩阵初始化
void PrintMGraph(MGraph G);//输出邻接矩阵
void AddVertex(ALGraph *G, int v);//增加顶点
void AddEdge(ALGraph *G, int v1, int v2, int w);//增加边和权
void DeleteVertex(ALGraph *G, int v);//删除顶点
void DeleteEdge(ALGraph *G, int v1, int v2, int w);//删除边和权
int FirstAdjVex(ALGraph *G, int v);//求第一个邻接顶点
int NextAdjVex(ALGraph *G, int v, int w);//求下一个邻接顶点
void DFS(MGraph G, int i, int *visited);//深度优先遍历
void DFSTraverse(MGraph G) ;//深度优先遍历整张图
void BFS(MGraph G, int i, int *visited);//广度优先遍历
void BFSTraverse(MGraph G);//广度优先遍历整张图

//获取顶点在邻接表中的位置
int LocateVex(ALGraph *G, int v){
    int i;
    for(i = 0; i < G->numVertexes; ++i){
        if(G->adjList[i].vertex == v){
            return i;
        }
    }
    printf("No Such Vertex!\n");
    return -1;
}

//邻接表初始化
void CreateALGraph(ALGraph *G){
    int i, j, k;
    int v1, v2;
    int w;
    ArcNode *p;
    printf("请输入顶点数和边数：\n");
    scanf("%d %d", &(G->numVertexes), &(G->numEdges));
    for(i = 0; i < G->numVertexes; ++i){
        printf("请输入第%d个顶点信息：\n", i+1);
        scanf("%d", &(G->adjList[i].vertex));
        G->adjList[i].firstarc = NULL;
    }
    for(k = 0; k < G->numEdges; ++k){
        printf("请输入第%d条边的起点和终点和权值：\n", k+1);
        scanf("%d %d %d", &v1, &v2, &w);
        i = LocateVex(G, v1);
        j = LocateVex(G, v2);
        p = (ArcNode*)malloc(sizeof(ArcNode));
        p->adjvex = j;
        p->weight = w;
        p->next = G->adjList[i].firstarc;
        G->adjList[i].firstarc = p;
    }
}

//输出邻接表
void PrintALGraph(ALGraph *G){
    int i;
    ArcNode *p;
    for(i = 0; i < G->numVertexes; ++i){
        printf("\n顶点%d的邻接表：", G->adjList[i].vertex);
        p = G->adjList[i].firstarc;
        while(p != NULL){
            printf(" -> %d (权值：%d)", G->adjList[p->adjvex].vertex, p->weight);
            p = p->next;
        }
        printf("\n");
    }
}

//增加顶点
void AddVertex(ALGraph *G, int v){
    G->adjList[G->numVertexes].vertex = v;
    G->adjList[G->numVertexes].firstarc = NULL;
    G->numVertexes++;
}

//增加边和权
void AddEdge(ALGraph *G, int v1, int v2, int w){
    int i = LocateVex(G, v1);
    int j = LocateVex(G, v2);
    ArcNode *p = (ArcNode*)malloc(sizeof(ArcNode));
    p->adjvex = j;
    p->weight = w;
    p->next = G->adjList[i].firstarc;
    G->adjList[i].firstarc = p;
    G->numEdges++;
}

//删除顶点
void DeleteVertex(ALGraph *G, int v){
    int i = LocateVex(G, v);
    if(i == -1) return;
    ArcNode *p, *q;
    for(int j = 0; j < G->numVertexes; ++j){
        if(j != i){
            p = G->adjList[j].firstarc;
            q = NULL;
            while(p){
                if(p->adjvex == i){
                    if(q){
                        q->next = p->next;
                        free(p);
                        p = q->next;
                    }else{
                        G->adjList[j].firstarc = p->next;
                        free(p);
                        p = G->adjList[j].firstarc;
                    }
                    G->numEdges--;
                }else{
                    q = p;
                    p = p->next;
                }
            }
        }
    }
    p = G->adjList[i].firstarc;
    while(p){
        q = p;
        p = p->next;
        free(q);
        G->numEdges--;
    }
    for(int j = i; j < G->numVertexes - 1; ++j){
        G->adjList[j] = G->adjList[j+1];
    }
    G->numVertexes--;
}

//删除边和权
void DeleteEdge(ALGraph *G, int v1, int v2, int w){
    int i = LocateVex(G, v1);
    int j = LocateVex(G, v2);
    ArcNode *p = G->adjList[i].firstarc;
    ArcNode *q = NULL;
    while(p){
        if(p->adjvex == j){
            if(q){
                q->next = p->next;
                free(p);
            }else{
                G->adjList[i].firstarc = p->next;
                free(p);
            }
            G->numEdges--;
            break;
        }
        q = p;
        p = p->next;
    }
}

//求第一个邻接顶点
int FirstAdjVex(ALGraph *G, int v){
    int i = LocateVex(G, v);
    if(i == -1) return -1;

    if(G->adjList[i].firstarc != NULL){
        return G->adjList[G->adjList[i].firstarc->adjvex].vertex;
    }
    else{
        printf("No Adjacent Vertex!\n");
        return -1;
    }
}

//求下一个邻接顶点
int NextAdjVex(ALGraph *G, int v, int w){
    // w = FirstAdjVex(G, v);
    int i = LocateVex(G, v);
    if(i == -1) return -1;
    ArcNode *p = G->adjList[i].firstarc;
    while(p != NULL && G->adjList[p->adjvex].vertex != w){
        p = p->next;
    }
    if(p != NULL && p->next != NULL){
        return G->adjList[p->next->adjvex].vertex;
    }else{
        printf("No Next Adjacent Vertex!\n");
        return -1;
    }
}

//邻接矩阵初始化
void CreateMGraph(MGraph *G) {
    int i, j, k, w;
    printf("请输入顶点数和边数：\n");
    scanf("%d %d", &G->numVertexes, &G->numEdges);
    for (i = 0; i < G->numVertexes; i++) {
        printf("请输入第%d个顶点信息：\n",i+1);
        scanf("%d", &G->vertex[i]);
    }
    for (i = 0; i < G->numVertexes; i++) {
        for (j = 0; j < G->numVertexes; j++) {
            G->arc[i][j] = INF;
        }
    }
    for (k = 0; k < G->numEdges; k++) {
        printf("请输入第%d条边的起点和终点及权值：\n",k+1);
        scanf("%d %d %d", &i, &j, &w);
        G->arc[i][j] = w;
    }
}

//输出邻接矩阵
void PrintMGraph(MGraph G) {
    int i, j;
    printf("邻接矩阵如下：\n");
    for (i = 0; i < G.numVertexes; i++) {
        for (j = 0; j < G.numVertexes; j++) {
            if(G.arc[i][j] == INF)
                printf("%4s", "∞");
            else
                printf("%3d", G.arc[i][j]);
        }
        printf("\n");
    }
}

//深度优先遍历
void DFS(MGraph G, int i, int *visited) {
    int j;
    visited[i] = 1;
    printf("%d ", G.vertex[i]);
    for (j = 0; j < G.numVertexes; j++) {
        if (G.arc[i][j] != INF && !visited[j]) {
            DFS(G, j, visited);
        }
    }
}

//深度优先遍历整张图
void DFSTraverse(MGraph G) {
    int i;
    int visited[MAXVEX];
    for (i = 0; i < G.numVertexes; i++) {
        visited[i] = 0;
    }
    printf("深度优先遍历结果为：\n");
    for (i = 0; i < G.numVertexes; i++) {
        if (!visited[i]) {
            DFS(G, i, visited);
        }
    }
}

//广度优先遍历
void BFS(MGraph G, int i, int *visited) {
    int j;
    int queue[MAXVEX], front = 0, rear = 0;
    printf("%d ", G.vertex[i]);
    visited[i] = 1;
    queue[rear++] = i;
    while (front < rear) {
        j = queue[front++];
        for (i = 0; i < G.numVertexes; i++) {
            if (G.arc[j][i] != INF && !visited[i]) {
                printf("%d ", G.vertex[i]);
                visited[i] = 1;
                queue[rear++] = i;
            }
        }
    }
}

//广度优先遍历整张图
void BFSTraverse(MGraph G) {
    int i;
    int visited[MAXVEX];
    for (i = 0; i < G.numVertexes; i++) {
        visited[i] = 0;
    }
    printf("广度优先遍历结果为：\n");
    for (i = 0; i < G.numVertexes; i++) {
        if (!visited[i]) {
            BFS(G, i, visited);
        }
    }
}

int main(){
    MGraph G1;
    ALGraph G2;
    int v1,v11,v21,w1;
    int v2,v12,v22,w2;
    int v3;
    int v4,w4;
    int firstAdjVex;
    int nextAdjVex;
    int n;
    int flag=1;
    while (flag)
    {
        printf("-------------------------------\n");
        printf("有向带权图：\n");
        printf("[1]:邻接矩阵初始化\n");
	    printf("[2]:输出邻接矩阵\n");
	    printf("[3]:邻接表初始化\n");
        printf("[4]:输出邻接表\n");
	    printf("[5]:增加顶点\n");
        printf("[6]:增加边和权\n");
        printf("[7]:删除顶点\n");
        printf("[8]:删除边和权\n");
        printf("[9]:求第一个邻接顶点\n");
        printf("[10]:求下一个邻接顶点\n");
        printf("[11]:深度优先遍历整张图\n");
        printf("[12]:广度优先遍历整张图\n");
	    printf("[0]:退出\n");
        printf("-------------------------------\n");
        printf("请输入功能编号:");
        scanf("%d",&n);
        switch (n)
        {
        case 1:
            CreateMGraph(&G1);
            break;

        case 2:
            PrintMGraph(G1);
            break;

        case 3:
            CreateALGraph(&G2);
            break;

        case 4:
            PrintALGraph(&G2);
            break;

        case 5:
            printf("请输入增加的顶点信息：\n");
            scanf("%d",&v1);
            AddVertex(&G2,v1);
            break;

        case 6:
            printf("请输入增加的边（起点到终点）和权信息：\n");
            scanf("%d %d %d",&v11, &v21, &w1);
            AddEdge(&G2,v11,v21,w1);
            break;    

        case 7:
            printf("请输入删除的顶点信息：\n");
            scanf("%d",&v2);
            DeleteVertex(&G2,v2);
            break;

        case 8:
            printf("请输入删除的边（起点到终点）和权信息：\n");
            scanf("%d %d %d",&v12, &v22, &w2);
            DeleteEdge(&G2,v12,v22,w2);
            break;

        case 9:
            printf("请输入需要求其第一个邻接顶点的顶点：\n");
            scanf("%d",&v3);
            printf("顶点%d的第一个邻接顶点:\n",v3);
            firstAdjVex = FirstAdjVex(&G2, v3);
            if(firstAdjVex != -1){
                printf("%d\n", firstAdjVex);
            }
            break;

        case 10:
            printf("请输入需要求其下一个邻接顶点的顶点和当前邻接顶点:\n");
            scanf("%d %d",&v4,&w4);//w为当前邻接顶点
            printf("顶点%d的下一个邻接顶点:\n",v4);
            nextAdjVex = NextAdjVex(&G2, v4, w4);
            if(nextAdjVex != -1){
                printf("%d\n", nextAdjVex);
            }
            break;        

        case 11:
            DFSTraverse(G1);
            printf("\n");
            break;

        case 12:
            BFSTraverse(G1);
            printf("\n");
            break;

        case 0:
            flag=0;
            break;

        default:
            break;
        }
    }
    return 0;
}