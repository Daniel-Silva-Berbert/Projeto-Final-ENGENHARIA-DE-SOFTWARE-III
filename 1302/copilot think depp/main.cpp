#include <bits/stdc++.h>
using namespace std;

struct Team {
    int id;
    int points;
    double scored;
    double conceded;
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    while (true) {
        int casos;
        if (scanf("%d", &casos) != 1) return 0;
        if (casos == 0) break;

        vector<Team> teams(casos + 1);
        for (int i = 1; i <= casos; ++i) {
            teams[i].id = i;
            teams[i].points = 0;
            teams[i].scored = 0.0;
            teams[i].conceded = 0.0;
        }

        int totalMatches = (casos * (casos - 1)) / 2;
        for (int m = 0; m < totalMatches; ++m) {
            int a, b;
            double pa, pb;
            scanf("%d %lf %d %lf", &a, &pa, &b, &pb);

            if (pa > pb) {
                teams[a].points += 2;
                teams[b].points += 1;
            } else {
                teams[a].points += 1;
                teams[b].points += 2;
            }

            teams[a].scored += pa;
            teams[a].conceded += pb;
            teams[b].scored += pb;
            teams[b].conceded += pa;
        }

        auto cmp = [](const Team &A, const Team &B) {
            if (A.points != B.points) return A.points > B.points;

            // calcular razão; se conceded == 0, tratar como divisão por 1
            double ra = (A.conceded == 0.0) ? A.scored : (A.scored / A.conceded);
            double rb = (B.conceded == 0.0) ? B.scored : (B.scored / B.conceded);

            const double eps = 1e-12;
            if (fabs(ra - rb) > eps) return ra > rb;

            if (fabs(A.scored - B.scored) > eps) return A.scored > B.scored;

            return A.id < B.id;
        };

        // ordenar apenas os índices 1..casos
        sort(teams.begin() + 1, teams.end(), cmp);

        static int instancia = 1;
        static bool first = true;
        if (!first) printf("\n");
        first = false;

        printf("Instancia %d\n", instancia++);
        for (int i = 1; i <= casos; ++i) {
            if (i > 1) printf(" ");
            printf("%d", teams[i].id);
        }
        printf("\n");
    }

    return 0;
}
