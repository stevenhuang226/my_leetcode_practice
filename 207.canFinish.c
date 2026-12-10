#include "shdstd.h"

typedef enum {
	NOT_VISITED,
	VISITED,
	VISITING
} VISIT_STATE;

typedef struct {
	int *head;
	int *to;
	int *next;
	size_t edges;
} ForwardStart;

ForwardStart *ForwardStart_Create(size_t h, size_t n)
{
	ForwardStart *fs = malloc(sizeof(ForwardStart));

	fs->head = malloc(h * sizeof(int));
	fs->next = malloc(2 * n * sizeof(int));
	fs->to = malloc(2 * n * sizeof(int));
	memset(fs->head, 0xff, h * sizeof(int));
	fs->edges = 0;

	return fs;
}

void ForwardStart_Link(ForwardStart *fs, int from, int to)
{
	fs->to[fs->edges] = to;
	fs->next[fs->edges] = fs->head[from];
	fs->head[from] = fs->edges;
	++fs->edges;
}

void ForwardStart_Free(ForwardStart *fs)
{
	free(fs->head);
	free(fs->to);
	free(fs->next);
	free(fs);
}

int8_t dfs(ForwardStart *fs, int cur, int8_t *visited)
{
	visited[cur] = VISITING;

	int nxt = fs->head[cur];
	while (nxt >= 0) {
		int trg = fs->to[nxt];
		nxt = fs->next[nxt];

		if (visited[trg] == VISITED)
			continue;

		if (visited[trg] == VISITING)
			return false;

		if (!dfs(fs, trg, visited))
			return false;
	}

	visited[cur] = VISITED;
	return true;
}

bool canFinish(int numCourse, int **prerequisites, int size, int *col_size)
{
	ForwardStart *fs;
	int8_t *visited;
	int8_t res = true;

	fs = ForwardStart_Create(numCourse + 8, size);

	for (int i = 0; i < size; ++i) {
		int f = prerequisites[i][0];
		int t = prerequisites[i][1];

		ForwardStart_Link(fs, f, t);
	}

	visited = malloc(numCourse * sizeof(int8_t));
	memset(visited, 0x00, numCourse * sizeof(int8_t));

	for (int i = 0; i < numCourse; ++i) {
		if (visited[i] == VISITED) continue;

		if (!dfs(fs, i, visited)) {
			res = false;
			goto cleanup;
		}
	}

cleanup:
	if (visited) {
		free(visited);
		visited = NULL;
	}
	if (fs) {
		ForwardStart_Free(fs);
		fs = NULL;
	}

	return res;
}
