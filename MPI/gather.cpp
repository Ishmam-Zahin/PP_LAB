#include <bits/stdc++.h>
#include <mpi.h>

using namespace std;

int main(int argc, char *argv[])
{
    MPI_Init(&argc, &argv);
    int mpiSize, mpiRank, nLocal;
    MPI_Comm_rank(MPI_COMM_WORLD, &mpiRank);
    MPI_Comm_size(MPI_COMM_WORLD, &mpiSize);
    vector<int> total, local;
    const int root = 0;
    if (mpiRank == root)
    {
        int n = atoi(argv[1]);
        nLocal = n / mpiSize;
        total.resize(n);
    }
    MPI_Bcast(&nLocal, 1, MPI_INT, root, MPI_COMM_WORLD);
    local.resize(nLocal);
    for (int i = 0; i < nLocal; i++)
    {
        local[i] = rand();
        cout << "rank: " << mpiRank << " initialized at " << i << " : " << local[i] << '\n';
    }
    MPI_Gather(&local[0], nLocal, MPI_INT, &total[0], nLocal, MPI_INT, root, MPI_COMM_WORLD);
    if (mpiRank == root)
    {
        cout << "gathered: \n";
        for (int x : total)
            cout << x << ' ';
        cout << '\n';
    }
    MPI_Finalize();
}