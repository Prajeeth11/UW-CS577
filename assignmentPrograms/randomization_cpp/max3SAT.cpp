#include <iostream>
#include <vector>
#include <cmath>

struct Clause
{
    int a, b, c;
};

// Precompute powers of 0.5
static const double INV_POW2[4] = {1.0, 0.5, 0.25, 0.125};

// Compute expected satisfied clauses with incremental update
static inline double computeExpected(const std::vector<Clause> &clauses, 
                                     const std::vector<int> &assignment)
{
    double sum = 0.0;
    
    for (const auto &cl : clauses)
    {
        const int lits[3] = {cl.a, cl.b, cl.c};
        int freeVars = 0;
        bool anyTrue = false;

        // Unroll loop for 3 literals
        for (int j = 0; j < 3; ++j)
        {
            const int lit = lits[j];
            const int var = (lit > 0) ? lit : -lit; // faster than abs
            const int assignVal = assignment[var];
            
            if (assignVal == 0)
            {
                ++freeVars;
            }
            else
            {
                const bool litValue = (lit > 0) ? (assignVal == 1) : (assignVal == -1);
                if (litValue)
                {
                    anyTrue = true;
                    break;
                }
            }
        }

        if (anyTrue)
        {
            sum += 1.0;
        }
        else if (freeVars > 0)
        {
            sum += 1.0 - INV_POW2[freeVars];
        }
    }

    return sum;
}

// Faster version that only computes delta for a single variable change
static inline double computeDelta(const std::vector<Clause> &clauses, 
                                  const std::vector<int> &assignment,
                                  int var, int newVal,
                                  const std::vector<std::vector<int>> &varToClauses)
{
    double delta = 0.0;
    
    for (int idx : varToClauses[var])
    {
        const Clause &cl = clauses[idx];
        const int lits[3] = {cl.a, cl.b, cl.c};
        
        // Compute old contribution
        int freeVarsOld = 0;
        bool anyTrueOld = false;
        for (int j = 0; j < 3; ++j)
        {
            const int lit = lits[j];
            const int v = (lit > 0) ? lit : -lit;
            const int assignVal = assignment[v];
            
            if (assignVal == 0)
            {
                ++freeVarsOld;
            }
            else
            {
                const bool litValue = (lit > 0) ? (assignVal == 1) : (assignVal == -1);
                if (litValue)
                {
                    anyTrueOld = true;
                    break;
                }
            }
        }
        
        double oldContrib = anyTrueOld ? 1.0 : (freeVarsOld > 0 ? 1.0 - INV_POW2[freeVarsOld] : 0.0);
        
        // Compute new contribution
        int freeVarsNew = 0;
        bool anyTrueNew = false;
        for (int j = 0; j < 3; ++j)
        {
            const int lit = lits[j];
            const int v = (lit > 0) ? lit : -lit;
            const int assignVal = (v == var) ? newVal : assignment[v];
            
            if (assignVal == 0)
            {
                ++freeVarsNew;
            }
            else
            {
                const bool litValue = (lit > 0) ? (assignVal == 1) : (assignVal == -1);
                if (litValue)
                {
                    anyTrueNew = true;
                    break;
                }
            }
        }
        
        double newContrib = anyTrueNew ? 1.0 : (freeVarsNew > 0 ? 1.0 - INV_POW2[freeVarsNew] : 0.0);
        delta += newContrib - oldContrib;
    }
    
    return delta;
}

int main()
{
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n, m;
    if (!(std::cin >> n >> m))
        return 0;

    std::vector<Clause> clauses;
    clauses.reserve(m);
    
    // Build variable-to-clause mapping for incremental updates
    std::vector<std::vector<int>> varToClauses(n + 1);

    for (int i = 0; i < m; ++i)
    {
        int x, y, z;
        std::cin >> x >> y >> z;
        clauses.push_back({x, y, z});
        
        varToClauses[std::abs(x)].push_back(i);
        varToClauses[std::abs(y)].push_back(i);
        varToClauses[std::abs(z)].push_back(i);
    }

    std::vector<int> assignment(n + 1, 0);
    double currentExp = computeExpected(clauses, assignment);

    for (int var = 1; var <= n; ++var)
    {
        // Compute delta if we set to +1
        double deltaIfTrue = computeDelta(clauses, assignment, var, 1, varToClauses);
        
        // Compute delta if we set to -1
        double deltaIfFalse = computeDelta(clauses, assignment, var, -1, varToClauses);

        if (currentExp + deltaIfTrue >= currentExp + deltaIfFalse)
        {
            assignment[var] = 1;
            currentExp += deltaIfTrue;
        }
        else
        {
            assignment[var] = -1;
            currentExp += deltaIfFalse;
        }
    }

    for (int i = 1; i <= n; ++i)
    {
        if (i > 1)
            std::cout << ' ';
        std::cout << assignment[i];
    }
    std::cout << '\n';

    return 0;
}