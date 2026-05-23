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
    ȥ���ַ�����β�հ��ַ�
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
    �ַ����ȽϺ���
    ���ڶԼ��� A �е�Ԫ�ذ��ֵ�������
*/
int cmpString(const void* p1, const void* p2) {
    const char* s1 = (const char*)p1;
    const char* s2 = (const char*)p2;

    return strcmp(s1, s2);
}

/*
    �������� {a,b,c} �ļ����ַ���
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
    ���� A �� A �е�������ż

    ע�⣺
    ���ﲻ�ٶ� pairs ����
    ��Ϊ�ڵ��� buildPairs ֮ǰ��A �Ѿ����ֵ����ź��ˡ�
    ����˫��ѭ�����ɵ���ż��Ȼ�����ֵ���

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
    �����ǰѡ�еĹ�ϵ

    selected[0...k-1] �д�ŵ��� pairs �����е��±�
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
    �������ɴ�СΪ k �����й�ϵ

    start����ǰ���Դ� pairs ���ĸ�λ�ÿ�ʼѡ
    depth����ǰ�Ѿ�ѡ�˶��ٸ���ż
    k������Ҫ���ɵĹ�ϵ��С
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
        ��ȡ����Ԫ��
    */
    parseSet(line);

    /*
        �Ƚ����� A ��Ԫ�ذ��ֵ�������
    */
    qsort(A, n, sizeof(A[0]), cmpString);

    /*
        �� A �Ѿ�����Ļ����ϣ�ֱ�ӹ��� A �� A
    */
    buildPairs();

    /*
        ��ϵ���� A �� A ���Ӽ���
        ����ϵ����ż������С���������
    */
    for (int k = 0; k <= pairCount; k++) {
        dfs(0, 0, k);
    }

    return 0;
}

//test1