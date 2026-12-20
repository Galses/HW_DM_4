#include <algorithm>
#include <iostream>
#include <vector>

using namespace std;

typedef vector<int> Clause;

// Читает дизъюнкт до нуля литералы сортируются, повторы убираются
Clause readClause() {
    Clause c;
    int lit;
    while (cin >> lit && lit != 0) {
        c.push_back(lit);
    }
    sort(c.begin(), c.end());
    c.erase(unique(c.begin(), c.end()), c.end());
    return c;
}

bool contains(const Clause& c, int lit) {
    return find(c.begin(), c.end(), lit) != c.end();
}

// Проверяет, что claimed получается из a и b резолюцией по переменной v
bool stepIsCorrect(const Clause& a, const Clause& b, int v, const Clause& claimed) {
    if (v <= 0) return false;

    const Clause* pos = &a;
    const Clause* neg = &b;
    if (!contains(*pos, v)) swap(pos, neg);
    if (!contains(*pos, v) || !contains(*neg, -v)) return false;

    Clause rest;
    for (int lit : *pos) {
        if (lit != v) rest.push_back(lit);
    }
    for (int lit : *neg) {
        if (lit != -v && !contains(rest, lit)) rest.push_back(lit);
    }

    // в остатке не должно быть пары l и -l
    for (int lit : rest) {
        if (contains(rest, -lit)) return false;
    }

    sort(rest.begin(), rest.end());
    return rest == claimed;
}

int main() {
    int n, m;
    cin >> n >> m;

    vector<Clause> clauses(n + 1);
    vector<bool> correct(n + 1, true);

    for (int i = 1; i <= n; i++) {
        clauses[i] = readClause();
    }

    bool allCorrect = true;

    for (int step = 1; step <= m; step++) {
        int id = n + step;
        int a, b, v;
        cin >> a >> b >> v;
        Clause claimed = readClause();

        bool good = false;
        if (a >= 1 && a < id && b >= 1 && b < id && correct[a] && correct[b]) {
            good = stepIsCorrect(clauses[a], clauses[b], v, claimed);
        }

        clauses.push_back(claimed);
        correct.push_back(good);
        if (!good) allCorrect = false;

        cout << "C" << id << (good ? ": OK" : ": ERROR") << "\n";
    }

    if (allCorrect && m > 0 && clauses.back().empty()) {
        cout << "ACCEPT\n";
    } else {
        cout << "REJECT\n";
    }
    return 0;
}