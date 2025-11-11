#include<iostream>
#include<vector>
#include<algorithm>

#define MAX 0x10000

using namespace std;

void solve(int start,const vector<vector<int>> &vertex) { //矩阵
	int n = static_cast<int>(vertex.size());

	vector<int> num(n, MAX);// v1 到每个点的最短距离
	vector<bool> Is_visited(n, false);// 是否已确定最短，也是用来存储最短路径的路径大小是多少
	vector<int> path(n, -1);// 存储路径的前驱，-1 表示无前驱（哨兵）,用于存储最短路径的路径到底是什么
	num[start] = 0;

	for (int i = 0; i < n; i++) {
		int u = -1;
		int minDist = MAX;
		for (int j = 0; j < n; j++) {
			if (!Is_visited[j] && num[j] < minDist) {
				u = j;
				minDist = num[j];
			}
		}

		if (u == -1) break;

		Is_visited[u] = true;
		for (int v = 0; v < n; v++) {
			if (!Is_visited[v] && vertex[u][v] != MAX) {
				int newDist = num[u] + vertex[u][v];
				if (newDist < num[v]) {
					num[v] = newDist;
					path[v] = u; // 记录前驱：通过 u 到达 v 更短
				}
			}
		}
	}

	// 输出距离与路径
	for (int i = 0; i < n; i++) {
		cout << "num[" << i << "] = ";
		if (num[i] == MAX) {
			cout << "MAX";
			cout << ", path = -";
		} else {
			cout << num[i];
			// 回溯路径
			vector<int> route;
			for (int cur = i; cur != -1; cur = path[cur]) {
				route.push_back(cur);
			}
			reverse(route.begin(), route.end());
			cout << ", path = ";
			for (size_t k = 0; k < route.size(); ++k) {
				if (k) cout << " -> ";
				cout << route[k];
			}
		}
		cout << endl;
	}
}

int main() {
	// 初始化图（邻接矩阵）
	int n = 7;
	vector<vector<int>> vertex(n, vector<int>(n, MAX));

	vertex[1][0] = 3;
	vertex[2][0] = 2;
	vertex[3][0] = 4;
	vertex[2][1] = 2;
	vertex[4][1] = 4;
	vertex[1][2] = 2;
	vertex[3][2] = 3;
	vertex[4][2] = 3;
	vertex[5][2] = 5;
	vertex[6][2] = 7;
	vertex[2][3] = 3;
	vertex[5][3] = 5;
	vertex[2][4] = 3;
	vertex[6][4] = 2;
	vertex[2][5] = 5;
	vertex[6][5] = 3;

	int start = 0;
	solve(start, vertex);
	return 0;
}