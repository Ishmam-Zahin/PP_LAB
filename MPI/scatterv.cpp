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
    vector<int> count(mpiSize);
    vector<int> total, local;
    vector<int> offset(mpiSize, 0);
    if (mpiRank == root)
    {
        int n = atoi(argv[1]);
        total.resize(n);
        cout << "main array: \n";
        for (int i = 0; i < n; i++)
        {
            total[i] = rand() % n;
            cout << total[i] << ' ';
        }
        cout << '\n';
        int sum = 0;
        for (int i = 0; i < mpiSize; i++)
        {
            count[i] = atoi(argv[i + 2]);
            if (i > 0)
            {
                offset[i] = sum;
            }
            sum += count[i];
        }
    }
    MPI_Bcast(&count[0], mpiSize, MPI_INT, root, MPI_COMM_WORLD);
    MPI_Bcast(&offset[0], mpiSize, MPI_INT, root, MPI_COMM_WORLD);
    local.resize(count[mpiRank]);
    MPI_Scatterv(&total[0], &count[0], &offset[0], MPI_INT, &local[0], count[mpiRank], MPI_INT, root, MPI_COMM_WORLD);

    for (int x : local)
    {
        cout << "rank: " << mpiRank << " element: " << x << '\n';
    }
    MPI_Finalize();
}