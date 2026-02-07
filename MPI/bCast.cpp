#include <bits/stdc++.h>
#include <mpi.h>

using namespace std;

int getFValue(int x)
{
    return x;
}

int main(int argc, char *argv[])
{
    if (argc != 2)
    {
        cerr << "no of arguments must be 1\n";
        return 1;
    }
    MPI_Init(&argc, &argv);

    int mpiSize, mpiRank;
    MPI_Comm_size(MPI_COMM_WORLD, &mpiSize);
    MPI_Comm_rank(MPI_COMM_WORLD, &mpiRank);
    const int root = 0;
    int n, nLocal;

    if (mpiRank == root)
    {
        n = atoi(argv[1]);
        nLocal = n / mpiSize;
    }
    MPI_Bcast(&n, 1, MPI_INT, root, MPI_COMM_WORLD);
    MPI_Bcast(&nLocal, 1, MPI_INT, root, MPI_COMM_WORLD);

    int xLocal = mpiRank * nLocal;
    if (mpiRank == (mpiSize - 1))
    {
        nLocal += (n % mpiSize);
    }

    int sLocal = 0;

    for (int i = xLocal; (i - xLocal) < nLocal; i++)
    {
        sLocal += getFValue(i);
    }

    // cout << "rank: " << mpiRank << " total rec: " << nLocal << " total sum: " << sLocal << '\n';
    int sGlobal = 0;
    MPI_Reduce(&sLocal, &sGlobal, 1, MPI_INT, MPI_SUM, root, MPI_COMM_WORLD);

    if (mpiRank == root)
    {
        cout << "global sum: " << sGlobal << '\n';
    }
    else
        cout << sGlobal << '\n';

    MPI_Finalize();
}