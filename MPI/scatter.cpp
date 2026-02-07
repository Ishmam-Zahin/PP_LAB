#include <bits/stdc++.h>
#include <mpi.h>

using namespace std;

int main(int argc, char *argv[])
{
    MPI_Init(&argc, &argv);
    int mpiSize, mpiRank, nLocal;
    MPI_Comm_rank(MPI_COMM_WORLD, &mpiRank);
    MPI_Comm_size(MPI_COMM_WORLD, &mpiSize);
    vector<int> v, rcv;
    const int root = 0;
    if (mpiRank == root)
    {
        int n = atoi(argv[1]);
        nLocal = n / mpiSize;
        v.resize(n);
        cout << "main array: \n";
        for (int i = 0; i < n; i++)
        {
            v[i] = i + 1;
            cout << v[i] << ' ';
        }
        cout << '\n';
    }
    MPI_Bcast(&nLocal, 1, MPI_INT, root, MPI_COMM_WORLD);
    rcv.resize(nLocal);
    MPI_Scatter(&v[0], nLocal, MPI_INT, &rcv[0], nLocal, MPI_INT, root, MPI_COMM_WORLD);

    for (int x : rcv)
    {
        cout << "rank: " << mpiRank << " element: " << x << '\n';
    }

    MPI_Finalize();
}