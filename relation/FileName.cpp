#define _CRT_SECURE_NO_WARNINGS

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define MAXN 20
#define MAXLEN 50
#define MAXPAIR 500

typedef struct {
    char first[MAXLEN];
    char second[MAXLEN];
} Pair;

int n;
char A[MAXN][MAXLEN];

Pair pairs[MAXPAIR];
int pairCount;

int selected[MAXPAIR];

/*
    去掉字符串首尾空白字符
*/
void trim(char* s) {
    int len = (int)strlen(s);

    while (len > 0 && isspace((unsigned char)s[len - 1])) {
        s[len - 1] = '\0';
        len--;
    }

    int start = 0;

    while (s[start] && isspace((unsigned char)s[start])) {
        start++;
    }

    if (start > 0) {
        memmove(s, s + start, strlen(s + start) + 1);
    }
}

/*
    字符串比较函数
    用于对集合 A 中的元素按字典序排序
*/
int cmpString(const void* p1, const void* p2) {
    const char* s1 = (const char*)p1;
    const char* s2 = (const char*)p2;

    return strcmp(s1, s2);
}

/*
    解析形如 {a,b,c} 的集合字符串
*/
void parseSet(char* line) {
    char* left = strchr(line, '{');
    char* right = strchr(line, '}');

    if (left == NULL || right == NULL || left > right) {
        return;
    }

    *right = '\0';
    left++;

    int count = 0;

    char* token = strtok(left, ",");

    while (token != NULL) {
        trim(token);

        if (strlen(token) > 0) {
            strcpy(A[count], token);
            count++;
        }

        token = strtok(NULL, ",");
    }

    n = count;
}

/*
    构造 A × A 中的所有序偶

    注意：
    这里不再对 pairs 排序。
    因为在调用 buildPairs 之前，A 已经按字典序排好了。
    所以双重循环生成的序偶天然就是字典序：

    <A[0],A[0]>
    <A[0],A[1]>
    ...
    <A[1],A[0]>
    <A[1],A[1]>
    ...
*/
void buildPairs() {
    pairCount = 0;

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            strcpy(pairs[pairCount].first, A[i]);
            strcpy(pairs[pairCount].second, A[j]);
            pairCount++;
        }
    }
}

/*
    输出当前选中的关系

    selected[0...k-1] 中存放的是 pairs 数组中的下标
*/
void printRelation(int k) {
    printf("{");

    for (int i = 0; i < k; i++) {
        if (i > 0) {
            printf(",");
        }

        int index = selected[i];

        printf("<%s,%s>", pairs[index].first, pairs[index].second);
    }

    printf("}\n");
}

/*
    回溯生成大小为 k 的所有关系

    start：当前可以从 pairs 的哪个位置开始选
    depth：当前已经选了多少个序偶
    k：本次要生成的关系大小
*/
void dfs(int start, int depth, int k) {
    if (depth == k) {
        printRelation(k);
        return;
    }

    for (int i = start; i < pairCount; i++) {
        selected[depth] = i;
        dfs(i + 1, depth + 1, k);
    }
}

int main() {
    char line[1000];

    scanf("%d", &n);
    getchar();

    fgets(line, sizeof(line), stdin);
    trim(line);

    /*
        提取集合元素
    */
    parseSet(line);

    /*
        先将集合 A 中元素按字典序排序
    */
    qsort(A, n, sizeof(A[0]), cmpString);

    /*
        在 A 已经有序的基础上，直接构造 A × A
    */
    buildPairs();

    /*
        关系就是 A × A 的子集。
        按关系中序偶个数从小到大输出。
    */
    for (int k = 0; k <= pairCount; k++) {
        dfs(0, 0, k);
    }

    return 0;
}

