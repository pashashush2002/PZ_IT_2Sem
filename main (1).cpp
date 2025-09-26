#include <bits/stdc++.h>
#include <conio.h>
#include <vector>
#include <map>
#include <iostream>
#include <string>
using namespace std;

void mapFunc(vector<string>& v)
{
    map<string, int> m;
    for (auto x : v) m[x]++;
    for (auto it = m.begin(); it != m.end(); ++it) {
        cout << "\n\t" << it->second << ": " << it->first;
    }
    cout << "\n";
}

void vectorFunc(int n1, int n2)
{
    vector<int> v1(n1), v2(n2);
    vector<int> intersection;
    double avg1 = 0, avg2 = 0;
    cout << "\n\t";
    for (int i = 0; i < n1; ++i) {
        v1[i] = rand() % 200 - 100;
        avg1 += v1[i];
        cout << v1[i] << ' ';
    }
    avg1 /= n1;
    cout << "\n\tavg: " << avg1 << "\n\t";

    for (int i = 0; i < n2; ++i) {
        v2[i] = rand() % 200 - 100;
        if (find(v1.begin(), v1.end(), v2[i]) != v1.end())
            intersection.push_back(v2[i]);
        avg2 += v2[i];
        cout << v2[i] << ' ';
    }
    avg2 /= n1;
    cout << "\n\tavg: " << avg2 << "\n\tѕересекающиес€ элементы: ";
    if (!intersection.size()) cout << "таковых нет";
    for (auto x : intersection) cout << x << ' ';
    cout << "\n";
}

bool isPassed(vector<int>& visitRecord)
{
    for (auto x : visitRecord)
        if (x == 1) return 0;
    return 1;
}

void stackFunc()
{
    cout << "\n\t¬ведите количество вершин графа: ";
    int n;
    cin >> n;
    cout << "\n\t¬ведите св€зи:\n";
    vector<vector<int>> v(n);
    int a;
    string input;
    for (int i = 0; i < n; ++i) {
        cout << "\t";
        cin.sync();
        getline(cin, input);
        while (input[0] == ' ') input.erase(0, 1);
        while (input.back() == ' ') input.pop_back(); // избавл€емс€ от крайних пробелов

        while (find(input.begin(), input.end(), ' ') != input.end()) {
            a = atoi(input.substr(0, input.find(' ')).c_str()); // берем подстроку с начала до первого пробела и переводим ее в int
            v[i].push_back(a - 1);
            input.erase(0, input.find(' ') + 1); // обрезаем строку до первого пробела включа€ пробел
        }

        a = atoi(input.c_str()); // берем последнее оставшеес€ число
        v[i].push_back(a - 1);
    }

    /*
    значени€ в visitRecord:
    0 - вершина не посещена
    1 - вершина будет посещена на следующей итерации
    2 - вершина посещена
    */
    vector<vector<bool>> hasPath(n, vector<bool>(n)); // ответ
    for (int i = 0; i < n; ++i)
        hasPath[i][i] = 1;

    for (int i = 0; i < n; ++i) {
        vector<int> visitRecord(n);
        for (auto x : v[i]) {
            if (!~x) break;
            visitRecord[x] = 1;
        }
        while (!isPassed(visitRecord)) { // isPassed если в массиве visitRecord нет ни одной единицы
            for (int j = 0; j < n; ++j) {
                if (visitRecord[j] == 1) {
                    hasPath[i][j] = 1;
                    for (auto x : v[j])
                        if (!~x) break;
                        else if (visitRecord[x] != 2) visitRecord[x] = 1;
                    visitRecord[j] = 2;
                }
            }
        }
    }

    cout << "\n\t  | ";
    for (int i = 1; i <= n; ++i) cout << i << "  ";
    cout << "\n\t--+-" << string(n * 3, '-');
    for (int i = 0; i < n; ++i) {
        cout << "\n\t" << i + 1 << " | ";
        for (int j = 0; j < n; ++j)
            cout << hasPath[i][j] << "  ";
    }
    cout << "\n";
}

int main()
{
    setlocale(0, "");
    string str;
    char ch = 'c';
    vector<string> v;
    while (ch != '\n')
    {
        ch = cin.get();
        while ((ch != ' ') && (ch != '\n'))
        {
            str += ch;
            ch = cin.get();
        }
        if (str != "") v.push_back(str);
        str = "";
    }
    mapFunc(v);
    int a, b;
    cin >> a >> b;
    vectorFunc(a, b);
    stackFunc();
    return 0;
}