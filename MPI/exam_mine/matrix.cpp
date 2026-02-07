#include <bits/stdc++.h>
#include <mpi.h>

using namespace std;

int main(int argc, char *argv[])
{
    MPI_Init(&argc, &argv);
    int mpiSize, mpiRank;
    MPI_Comm_size(MPI_COMM_WORLD, &mpiSize);
    MPI_Comm_rank(MPI_COMM_WORLD, &mpiRank);
    const int root = 0;
    int k = 1000, n = 2, m = 3, p = 2, kLocal;
    int rGlobal[k][n][p], b[k][n][m], c[k][m][p];
    vector<int> countb(mpiSize), countc(mpiSize), countr(mpiSize), offsetb(mpiSize, 0), offsetc(mpiSize, 0), offsetr(mpiSize, 0);
    if (mpiRank == root)
    {
        kLocal = k / mpiSize;
        for (int i = 0; i < mpiSize; i++)
        {
            countb[i] = kLocal;
            countc[i] = kLocal;
            countr[i] = kLocal;
            if (i == (mpiSize - 1))
            {
                countb[i] += (k % mpiSize);
                countc[i] += (k % mpiSize);
                countr[i] += (k % mpiSize);
            }
        }
        int sumb = 0, sumc = 0, sumr = 0;
        for (int i = 0; i < mpiSize; i++)
        {
            countb[i] = (countb[i] * n * m);
            countc[i] = (countc[i] * m * p);
            countr[i] = (countr[i] * n * p);
            if (i > 0)
            {
                offsetb[i] = sumb;
                offsetc[i] = sumc;
                offsetr[i] = sumr;
            }
            sumb += countb[i];
            sumc += countc[i];
            sumr += countr[i];
        }

        for (int x = 0; x < k; x++)
        {
            for (int i = 0; i < n; i++)
            {
                for (int j = 0; j < m; j++)
                {
                    b[x][i][j] = rand() % 3;
                }
            }
        }

        for (int x = 0; x < k; x++)
        {
            for (int i = 0; i < m; i++)
            {
                for (int j = 0; j < p; j++)
                {
                    c[x][i][j] = rand() % 3;
                }
            }
        }
    }
    MPI_Bcast(&kLocal, 1, MPI_INT, root, MPI_COMM_WORLD);
    MPI_Bcast(&countb[0], mpiSize, MPI_INT, root, MPI_COMM_WORLD);
    MPI_Bcast(&countc[0], mpiSize, MPI_INT, root, MPI_COMM_WORLD);
    MPI_Bcast(&countr[0], mpiSize, MPI_INT, root, MPI_COMM_WORLD);
    MPI_Bcast(&offsetb[0], mpiSize, MPI_INT, root, MPI_COMM_WORLD);
    MPI_Bcast(&offsetc[0], mpiSize, MPI_INT, root, MPI_COMM_WORLD);
    MPI_Bcast(&offsetr[0], mpiSize, MPI_INT, root, MPI_COMM_WORLD);

    if (mpiRank == (mpiSize - 1))
    {
        kLocal += (k % mpiSize);
    }
    int bLocal[kLocal][n][m], cLocal[kLocal][m][p];
    int rLocal[kLocal][n][p];
    memset(rLocal, 0, sizeof(rLocal));

    MPI_Scatterv(b, &countb[0], &offsetb[0], MPI_INT, bLocal, (kLocal * n * m), MPI_INT, root, MPI_COMM_WORLD);
    MPI_Scatterv(c, &countc[0], &offsetc[0], MPI_INT, cLocal, (kLocal * m * p), MPI_INT, root, MPI_COMM_WORLD);

    MPI_Barrier(MPI_COMM_WORLD);
    double startTime = MPI_Wtime();

    for (int x = 0; x < kLocal; x++)
    {
        for (int i = 0; i < n; i++)
        {
            for (int j = 0; j < m; j++)
            {
                for (int kk = 0; kk < p; kk++)
                {
                    rLocal[x][i][kk] += bLocal[x][i][j] * cLocal[x][j][kk];
                }
            }
        }
    }

    double endTime = MPI_Wtime();

    cout << "process with rank: " << mpiRank << " took time: " << (endTime - startTime) << '\n';

    MPI_Gatherv(rLocal, (kLocal * n * p), MPI_INT, rGlobal, &countr[0], &offsetr[0], MPI_INT, root, MPI_COMM_WORLD);

    // if (mpiRank == root)
    // {
    //     for (int x = 0; x < k; x++)
    //     {
    //         cout << "matrix: " << x << '\n';
    //         for (int i = 0; i < n; i++)
    //         {
    //             for (int j = 0; j < p; j++)
    //             {
    //                 cout << rGlobal[x][i][j] << ' ';
    //             }
    //             cout << '\n';
    //         }
    //     }
    // }

    MPI_Finalize();
}