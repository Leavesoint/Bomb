#include <iostream>
#include <vector>
#include <random> // 随机数头文件
#include <cassert> // 断言头文件
#include <algorithm>
using namespace std;

random_device rd;
mt19937 rng(rd()); // 随机数种子
int di[] = {1, -1, 0, 0, 1, 1, -1, -1}; // 定义八个方向
int dj[] = {0, 0, 1, -1, 1, -1, 1, -1};

struct ANSI { // ANSI结构体，包含两个和ANSI转义序列有关的函数
    static string replace(int row, int col, char c) { // 利用ANSI将指定位置的字符替换为指定字符
        string ret = "";
        ret += "\033[s\033[";
        ret += to_string(row);
        ret += ";";
        ret += to_string(col + 1);
        ret += "H\b";
        ret += c;
        ret += "\033[u";
        return ret;
    }

    static string move_and_clear(int row, int col) { // 利用ANSI移动光标并清除目标行
        string ret = "";
        ret += "\033[";
        ret += to_string(row);
        ret += ";";
        ret += to_string(col + 1);
        ret += "H\033[K";
        return ret;
    }
};

class Bomb {
private:
    int col, row, count; // 行数、列数、地雷数
    bool game_is_over; // 游戏是否结束
    vector<vector<int>> data; // 二维数组用于数据存储

    void pack(const vector<int>& origin, vector<vector<int>>& target, int r, int c) const { // 把一维数组打包为二维数组
        assert(target.empty());
        for (int i = 0; i < r; i++) {
            vector<int> temp;
            for (int j = 0; j < c; j ++) {
                temp.push_back(origin[c * i + j]);
            }
            target.push_back(temp);
        }
    } 

    void update(int r, int c) { // 如果点到周围地雷数为0的格子，会调用这个函数
        vector<vector<bool>> vis(row, vector<bool>(col, false));
        auto dfs = [&](auto&& self, int i, int j)->void { // 深度优先搜索算法，核心逻辑
            if (i < 0 || i >= row || j < 0 || j >= col || vis[i][j]) return;
            vis[i][j] = true;
            cout << ANSI::replace(i + 1, j + 1, '0' + data[i][j]) << flush;
            if (data[i][j] != 0) return;
            for (int k = 0; k < 4; k++) {
                int ni = i + di[k];
                int nj = j + dj[k];
                self(self, ni, nj);
            }
        };
        dfs(dfs, r, c);
    }
    
    void init() const { // 初始化为'-'
        for (int i = 0; i < row; i++) {
            for (int j = 0; j < col; j++) {
                cout << '-';
            }
            cout << '\n';
        }
    }
public:
    Bomb(int r, int c, int cnt) : row(r), col(c), count(cnt), game_is_over(false) {
        assert(cnt < r * c && cnt > 0); // 断言地雷数大于零且小于行数乘列数，否则报错
        assert(r > 0 && c > 0); // 断言行列数大于零，否则报错
        data.resize(r, vector<int>(c));
        vector<int> origin; // 原始数组
        vector<vector<int>> packed_origin; // 将原始数组打包后得到的数组
        for (int i = 0; i < cnt; i++)
            origin.push_back(0); // 0代表地雷
        for (int i = cnt; i < r * c; i++) 
            origin.push_back(1); // 1代表非地雷
        shuffle(origin.begin(), origin.end(), rng); // 随机打乱
        pack(origin, packed_origin, r, c); // 打包

        for (int i = 0; i < row; i++) { // 嵌套循环生成data
            for (int j = 0; j < col; j++) {
                if (packed_origin[i][j] == 0) {
                    data[i][j] = -1;
                    continue;
                } 
                int sum = 0;
                for (int k = 0; k < 8; k++) {
                    int ni = i + di[k];
                    int nj = j + dj[k];
                    if (ni < 0 || ni >= row || nj < 0 || nj >= col) continue;
                    if (packed_origin[ni][nj] == 0) sum++;
                }
                data[i][j] = sum;
            }
        }
    }

    static void main_loop(int r, int c, int cnt) { // 主循环
        Bomb bomb(r, c, cnt);
        bomb.init();
        int i, j;
        while (!bomb.game_is_over) {
            cout << ANSI::move_and_clear(r + 1, 0) << "输入行列数：\n";
            cin >> i >> j;
            cout << ANSI::move_and_clear(r + 2, 0) << flush;
            assert(i >= 0 && i < bomb.row);
            assert(j >= 0 && j < bomb.col);
            if (bomb.data[i][j] == -1) {
                cout << ANSI::move_and_clear(r + 3, 0) << "哈！你踩到地雷了！" << flush;
                bomb.game_is_over = true;
            }
            else if (bomb.data[i][j] == 0) {
                bomb.update(i, j);
            }
            else {
                cout << ANSI::replace(i + 1, j + 1, '0' + bomb.data[i][j]) << flush;
            }
        }
    }
};

int main() {
    #ifdef _WIN32
    system("chcp 65001");
    system("cls");
    #else
    system("clear");
    #endif
    Bomb::main_loop(10, 10, 15); // 可以在这里修改行数、列数、地雷数
    system("pause");
    return 0;
}