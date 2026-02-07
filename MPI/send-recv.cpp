#include <bits/stdc++.h>
#include <mpi.h>

using namespace std;

int main(int argc, char *argv[])
{
    MPI_Init(&argc, &argv);
    int mpiSize, mpiRank;
    const int root = 0;
    MPI_Comm_size(MPI_COMM_WORLD, &mpiSize);
    MPI_Comm_rank(MPI_COMM_WORLD, &mpiRank);

    int n, m, nLocal, time;
    if (mpiRank == root)
    {
        n = atoi(argv[1]);
        m = atoi(argv[2]);
        time = atoi(argv[3]);
        nLocal = n / mpiSize;
    }
    MPI_Bcast(&n, 1, MPI_INT, root, MPI_COMM_WORLD);
    MPI_Bcast(&m, 1, MPI_INT, root, MPI_COMM_WORLD);
    MPI_Bcast(&nLocal, 1, MPI_INT, root, MPI_COMM_WORLD);
    MPI_Bcast(&time, 1, MPI_INT, root, MPI_COMM_WORLD);

    if (mpiRank == (mpiSize - 1))
    {
        nLocal += (n % mpiSize);
    }

    int nLocalPadd = nLocal + 2, mLocalPadd = m + 2;
    vector<vector<int>> curr(nLocalPadd, vector<int>(mLocalPadd, 0));
    vector<vector<int>> nxt(nLocalPadd, vector<int>(mLocalPadd, 0));
    int upperRank = (mpiRank - 1 + mpiSize) % mpiSize;
    int lowerRank = (mpiRank + 1) % mpiSize;

    for (int i = 1; i <= nLocal; i++)
    {
        for (int j = 1; j <= m; j++)
        {
            curr[i][j] = (rand() % 2);
        }
    }

    // cout << "my rank: " << mpiRank << " upper: " << upperRank << " lower: " << lowerRank << '\n';

    for (int t = 0; t < time; t++)
    {
        MPI_Send(&curr[1][1], m, MPI_INT, upperRank, 0, MPI_COMM_WORLD);
        MPI_Send(&curr[nLocal][1], m, MPI_INT, lowerRank, 0, MPI_COMM_WORLD);

        MPI_Recv(&curr[0][1], m, MPI_INT, upperRank, 0, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
        MPI_Recv(&curr[nLocalPadd - 1][1], m, MPI_INT, lowerRank, 0, MPI_COMM_WORLD, MPI_STATUS_IGNORE);

        for (int i = 0; i < nLocalPadd; i++)
        {
            curr[i][0] = curr[i][m];
            curr[i][mLocalPadd - 1] = curr[i][1];
        }

        // show output

        if (mpiRank != root)
        {
            for (int i = 1; i <= nLocal; i++)
            {
                MPI_Send(&curr[i][1], m, MPI_INT, root, 0, MPI_COMM_WORLD);
            }
        }
        else
        {
            cout << "at timestamp: " << t << " output is ------------------\n";
            for (int i = 1; i <= nLocal; i++)
            {
                for (int j = 1; j <= m; j++)
                {
                    cout << curr[i][j] << ' ';
                }
                cout << '\n';
            }
            for (int r = 1; r < mpiSize; r++)
            {
                int ct = nLocal;
                if (r == (mpiSize - 1))
                {
                    ct += (n % mpiSize);
                }

                while (ct--)
                {
                    vector<int> tmp(m, 0);
                    MPI_Recv(&tmp[0], m, MPI_INT, r, 0, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
                    for (int x : tmp)
                        cout << x << ' ';
                    cout << '\n';
                }
            }
        }

        // update
        for (int i = 1; i <= nLocal; i++)
        {
            for (int j = 1; j <= m; j++)
            {
                int totalActive = 0;

                for (int ni = i - 1; ni <= i + 1; ni++)
                {
                    for (int nj = j - 1; nj <= j + 1; nj++)
                    {
                        if (ni != i && nj != j)
                        {
                            if (curr[ni][nj] == 1)
                                totalActive++;
                        }
                    }
                }

                if (totalActive < 2)
                {
                    nxt[i][j] = 0;
                }
                if (curr[i][j] == 1 && (totalActive == 2 || totalActive == 3))
                {
                    nxt[i][j] = 1;
                }
                if (totalActive > 3)
                {
                    nxt[i][j] = 0;
                }
                if (curr[i][j] == 0 && totalActive == 3)
                {
                    nxt[i][j] = 1;
                }
            }
        }

        for (int i = 1; i <= nLocal; i++)
        {
            for (int j = 1; j <= m; j++)
            {
                curr[i][j] = nxt[i][j];
            }
        }
    }

    MPI_Finalize();
}