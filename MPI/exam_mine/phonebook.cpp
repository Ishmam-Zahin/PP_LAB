#include <bits/stdc++.h>
#include <mpi.h>

using namespace std;

void readFiles(vector<string> &fileNames, vector<string> &lines)
{
    for (string fileName : fileNames)
    {
        ifstream file(fileName);
        if (!file.is_open())
        {
            cout << "couldn't open file: " << fileName << " skipping...\n";
        }
        else
        {
            string line;
            while (getline(file, line))
            {
                if (!line.empty())
                {
                    lines.push_back(line);
                }
            }
        }
        file.close();
    }
}

void stringToVector(string &bigLine, vector<string> &lines)
{
    int pos = 0;
    for (int i = 0; i < bigLine.size(); i++)
    {
        if (bigLine[i] == '\n')
        {
            string tmp = bigLine.substr(pos, (i - pos));
            pos = i + 1;
            lines.push_back(tmp);
        }
    }
}

int main(int argc, char *argv[])
{
    MPI_Init(&argc, &argv);
    int mpiSize, mpiRank;
    const int root = 0;
    MPI_Comm_size(MPI_COMM_WORLD, &mpiSize);
    MPI_Comm_rank(MPI_COMM_WORLD, &mpiRank);
    vector<string> lines;
    vector<int> counts(mpiSize), offset(mpiSize);
    string bigLine = "";
    string searchWord = argv[argc - 1];
    if (mpiRank == root)
    {
        vector<string> fileNames;
        for (int i = 1; i < argc - 1; i++)
        {
            fileNames.push_back(argv[i]);
        }
        readFiles(fileNames, lines);
        int n = lines.size();
        int nLocal = n / mpiSize;
        for (int i = 0; i < mpiSize; i++)
        {
            counts[i] = nLocal;
            if (i == (mpiSize - 1))
            {
                counts[i] += (n % mpiSize);
            }
        }

        int ct = 0, rk = 0, pv = 0;
        // cout << n << ' ' << nLocal << '\n';
        for (int i = 0; i < n; i++)
        {
            bigLine += lines[i] + '\n';
            ct++;
            if (ct == counts[rk])
            {
                counts[rk] = (bigLine.size() - pv);
                if (rk < (mpiSize - 1))
                {
                    offset[rk + 1] = bigLine.size();
                }
                ct = 0;
                pv += counts[rk];
                rk++;
            }
        }
    }

    MPI_Bcast(&counts[0], mpiSize, MPI_INT, root, MPI_COMM_WORLD);
    MPI_Bcast(&offset[0], mpiSize, MPI_INT, root, MPI_COMM_WORLD);
    char *bigLineLocalBuff = new char[counts[mpiRank]];
    MPI_Scatterv(bigLine.c_str(), &counts[0], &offset[0], MPI_CHAR, bigLineLocalBuff, counts[mpiRank], MPI_CHAR, root, MPI_COMM_WORLD);
    string bigLineLocal(bigLineLocalBuff);
    vector<string> linesLocal;
    stringToVector(bigLineLocal, linesLocal);
    vector<string> matchedLocal;

    MPI_Barrier(MPI_COMM_WORLD);
    double startTime = MPI_Wtime();
    for (string s : linesLocal)
    {
        if (s.find(searchWord) != string::npos)
        {
            matchedLocal.push_back(s);
        }
    }
    double endTime = MPI_Wtime();
    cout << "process with rank: " << mpiRank << " finished in: " << (endTime - startTime) << '\n';
    string matchBigLineLocal = "";
    for (string s : matchedLocal)
    {
        matchBigLineLocal += (s + "\n");
    }
    int countLocal = matchBigLineLocal.size();
    vector<int> countr(mpiSize), offsetr(mpiSize);
    MPI_Gather(&countLocal, 1, MPI_INT, &countr[0], 1, MPI_INT, root, MPI_COMM_WORLD);
    int matchN;
    if (mpiRank == root)
    {
        matchN = countr[0];
        for (int i = 1; i < mpiSize; i++)
        {
            offsetr[i] = matchN;
            matchN += countr[i];
        }
    }
    MPI_Bcast(&matchN, 1, MPI_INT, root, MPI_COMM_WORLD);
    MPI_Bcast(&countr[0], mpiSize, MPI_INT, root, MPI_COMM_WORLD);
    MPI_Bcast(&offsetr[0], mpiSize, MPI_INT, root, MPI_COMM_WORLD);

    char *matchBigLine = new char[matchN + 1];
    MPI_Gatherv(matchBigLineLocal.c_str(), countr[mpiRank], MPI_CHAR, matchBigLine, &countr[0], &offsetr[0], MPI_CHAR, root, MPI_COMM_WORLD);
    matchBigLine[matchN] = '\0';

    if (mpiRank == root)
    {
        // cout << matchBigLine;
        ofstream outFile("output.txt");
        if (!outFile)
        {
            cerr << "no file exist!\n";
            return 1;
        }
        outFile << matchBigLine;
        cout << "output finished!!!\n";
        outFile.close();
    }

    MPI_Finalize();
}