#include <bits/stdc++.h>
#include <mpi.h>

using namespace std;

int main(int argc, char *argv[])
{
    MPI_Init(&argc, &argv);
    int mpiSize, mpiRank;
    MPI_Comm_rank(MPI_COMM_WORLD, &mpiRank);
    MPI_Comm_size(MPI_COMM_WORLD, &mpiSize);
    const int root = 0;
    vector<int> count(mpiSize), offset(mpiSize, 0);
    vector<int> total, local;
    if (mpiRank == root)
    {
        int n = 0;
        for (int i = 0; i < mpiSize; i++)
        {
            count[i] = atoi(argv[i + 1]);
            if (i > 0)
            {
                offset[i] = n;
            }
            n += count[i];
        }
        total.resize(n);
    }
    MPI_Bcast(&count[0], mpiSize, MPI_INT, root, MPI_COMM_WORLD);
    MPI_Bcast(&offset[0], mpiSize, MPI_INT, root, MPI_COMM_WORLD);
    local.resize(count[mpiRank]);
    for (int i = 0; i < count[mpiRank]; i++)
    {
        local[i] = rand() % count[mpiRank];
        cout << "rank: " << mpiRank << " initialized at " << i << " : " << local[i] << '\n';
    }
    MPI_Gatherv(&local[0], count[mpiRank], MPI_INT, &total[0], &count[0], &offset[0], MPI_INT, root, MPI_COMM_WORLD);

    if (mpiRank == root)
    {
        cout << "received main array: \n";
        for (int x : total)
            cout << x << ' ';
        cout << '\n';
    }
    MPI_Finalize();
}