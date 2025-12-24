#include <iostream>
#include <vector>
#include <fstream>
#include <functional>
using namespace std;

void printWelcomeMessage();

void printWelcomeMessage() {
    cout << "     ПРОГРАММА ДЛЯ ИГРЫ 'ПЛАЧЬ, РЕКА'\n";
    cout << "Программа определит победителя при оптимальной игре\n";
    cout << "YES = Cry выигрывает, NO = River выигрывает\n";
    cout << " \n";
}

int main() {
    setlocale(LC_ALL, "Rus");
    printWelcomeMessage();

    ifstream input_file("input.txt");
    if (!input_file) {
        cerr << "Ошибка: Не найден файл input.txt" << endl;
        return 1;
    }

    int t;
    if (!(input_file >> t)) {
        cerr << "Ошибка: Не удалось прочитать количество тестов" << endl;
        return 1;
    }

    // Проверка 1: отрицательное количество тестов
    if (t < 0) {
        cerr << "Ошибка: Количество тестов не может быть отрицательным: " << t << endl;
        return 1;
    }

    vector<string> answers;

    while (t--) {
        int n, m, q;
        if (!(input_file >> n >> m >> q)) {
            cerr << "Ошибка: Не удалось прочитать n, m, q" << endl;
            return 1;
        }

        // Проверка 2: отрицательные значения n, m, q
        if (n < 0 || m < 0 || q < 0) {
            cerr << "Ошибка: n, m, q не могут быть отрицательными: "
                << n << " " << m << " " << q << endl;
            return 1;
        }

        // Проверка 3: некорректный номер вершины
        if (n == 0) {
            cerr << "Ошибка: Количество вершин должно быть положительным" << endl;
            return 1;
        }

        vector<vector<int>> adj(n + 1);
        vector<bool> red(n + 1, false);

        for (int i = 0; i < m; i++) {
            int u, v;
            if (!(input_file >> u >> v)) {
                cerr << "Ошибка: Не удалось прочитать ребро " << i + 1 << endl;
                return 1;
            }

            // Проверка 4: некорректные номера вершин
            if (u <= 0 || u > n || v <= 0 || v > n) {
                cerr << "Ошибка: Некорректный номер вершины в ребре "
                    << u << " -> " << v << " (допустимо: 1.." << n << ")" << endl;
                return 1;
            }

            adj[u].push_back(v);
        }

        vector<pair<int, int>> queries;
        for (int i = 0; i < q; i++) {
            int type, u;
            if (!(input_file >> type >> u)) {
                cerr << "Ошибка: Не удалось прочитать запрос " << i + 1 << endl;
                return 1;
            }

            // Проверка 5: некорректный тип запроса
            if (type != 1 && type != 2) {
                cerr << "Ошибка: Неверный тип запроса: " << type << " (допустимо: 1 или 2)" << endl;
                return 1;
            }

            // Проверка 6: некорректный номер вершины в запросе
            if (u <= 0 || u > n) {
                cerr << "Ошибка: Некорректный номер вершины в запросе: "
                    << u << " (допустимо: 1.." << n << ")" << endl;
                return 1;
            }

            queries.push_back({ type, u });
        }

        // ПРАВИЛЬНАЯ классификация P/N позиций
        vector<int> state(n + 1, -1);
        vector<bool> computed(n + 1, false);

        function<int(int)> classify = [&](int v) -> int {
            if (computed[v]) return state[v];

            if (red[v]) {
                state[v] = 0;
                computed[v] = true;
                return 0;
            }

            if (adj[v].empty()) {
                state[v] = 1;
                computed[v] = true;
                return 1;
            }

            for (int to : adj[v]) {
                if (adj[to].empty() && !red[to]) {
                    state[v] = 1;
                    computed[v] = true;
                    return 1;
                }
            }

            for (int to : adj[v]) {
                if (red[to]) continue;

                bool river_can_win = false;

                for (int river_to : adj[to]) {
                    if (red[river_to]) {
                        river_can_win = true;
                        break;
                    }

                    int next_state = classify(river_to);
                    if (next_state == 0) {
                        river_can_win = true;
                        break;
                    }
                }

                if (!river_can_win) {
                    state[v] = 1;
                    computed[v] = true;
                    return 1;
                }
            }

            state[v] = 0;
            computed[v] = true;
            return 0;
            };

        auto recalc = [&]() {
            fill(state.begin(), state.end(), -1);
            fill(computed.begin(), computed.end(), false);
            };

        // Обработка запросов
        for (auto& query : queries) {
            int type = query.first;
            int u = query.second;

            if (type == 1) {
                red[u] = true;
                recalc();
            }
            else {
                if (red[u]) {
                    answers.push_back("NO");
                    continue;
                }

                if (adj[u].empty()) {
                    answers.push_back("YES");
                    continue;
                }

                int result = classify(u);
                if (result == 1) {
                    answers.push_back("YES");
                }
                else {
                    answers.push_back("NO");
                }
            }
        }
    }

    input_file.close();

    // Вывод ответов
    cout << "\nРезультаты:\n";
    for (const string& ans : answers) {
        cout << ans << endl;
    }
}