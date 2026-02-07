// %%writefile matrix.cu
#include <bits/stdc++.h>
#include <cuda.h>

using namespace std;

__global__ void mykernel(float *a, float *b, float *c, int k, int n, int m, int p, int nB, int nT, int total, int gOffsetA, int gOffsetB, int gOffsetC)
{
    int tId = threadIdx.x;
    int bId = blockIdx.x;
    int kLocal = total / nB;
    int bOffset = (kLocal * bId * n * m) + (tId * n * m) + gOffsetB;
    int cOffset = (kLocal * bId * m * p) + (tId * m * p) + gOffsetC;
    int aOffset = (kLocal * bId * n * p) + (tId * n * p) + gOffsetA;
    int bMax = (kLocal * bId * n * m), cMax = (kLocal * bId * m * p), aMax = (kLocal * bId * n * p);
    if (bId == (nB - 1))
    {
        kLocal += total % nB;
    }
    bMax += kLocal * n * m;
    cMax += kLocal * m * p;
    aMax += kLocal * n * p;
    if (bOffset >= bMax || cOffset >= cMax || aOffset >= aMax)
    {
        return;
    }
    // printf("block: %d thread: %d offset: %d maxOffset: %d\n", bId, tId, bOffset, bMax);

    // matrix multiplication
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < m; j++)
        {
            for (int kk = 0; kk < p; kk++)
            {
                a[(i * p) + kk + aOffset] += b[(i * m) + j + bOffset] * c[(j * p) + kk + cOffset];
            }
        }
    }
}

int main(int argc, char const *argv[])
{
    int k = atoi(argv[1]), n = atoi(argv[2]), m = atoi(argv[3]), p = atoi(argv[4]), nB = atoi(argv[5]), nT = atoi(argv[6]);
    int sizeA = k * n * p * sizeof(float);
    int sizeB = k * n * m * sizeof(float);
    int sizeC = k * m * p * sizeof(float);

    float *a = new float[sizeA], *b = new float[sizeB], *c = new float[sizeC];
    float *d_a, *d_b, *d_c;

    cudaMalloc(&d_a, sizeA);
    cudaMalloc(&d_b, sizeB);
    cudaMalloc(&d_c, sizeC);

    for (int i = 0; i < sizeB; i++)
        b[i] = (rand() % 5);
    for (int i = 0; i < sizeC; i++)
        c[i] = (rand() % 5);
    for (int i = 0; i < sizeA; i++)
        a[i] = 0;

    cudaMemcpy(d_a, a, sizeA, cudaMemcpyHostToDevice);
    cudaMemcpy(d_b, b, sizeB, cudaMemcpyHostToDevice);
    cudaMemcpy(d_c, c, sizeC, cudaMemcpyHostToDevice);

    int tmp = k;
    int gOffsetA = 0, gOffsetB = 0, gOffsetC = 0;

    while (tmp > 0)
    {
        int total = min((nB * nT), tmp);
        mykernel<<<nB, nT>>>(d_a, d_b, d_c, k, n, m, p, nB, nT, total, gOffsetA, gOffsetB, gOffsetC);

        tmp -= total;
        gOffsetB += (total * n * m);
        gOffsetC += (total * m * p);
        gOffsetA += (total * n * p);
    }
    cudaDeviceSynchronize();

    cudaMemcpy(a, d_a, sizeA, cudaMemcpyDeviceToHost);

    /*cout<<"matix b---------------\n";

    for(int x = 0; x < k; x++){
      cout<<"Matrix "<<x<<" \n";
      for(int i = 0; i < n; i++){
        for(int j = 0; j < m; j++){
          float tmp = b[(x * n * m) + (i * m) + j];
          cout<<tmp<<" ";
        }
        cout<<'\n';
      }
    }

    cout<<"matix c---------------\n";

    for(int x = 0; x < k; x++){
      cout<<"Matrix "<<x<<" \n";
      for(int i = 0; i < m; i++){
        for(int j = 0; j < p; j++){
          float tmp = c[(x * m * p) + (i * p) + j];
          cout<<tmp<<" ";
        }
        cout<<'\n';
      }
    }

    cout<<"matix a---------------\n";

    for(int x = 0; x < k; x++){
      cout<<"Matrix "<<x<<" \n";
      for(int i = 0; i < n; i++){
        for(int j = 0; j < p; j++){
          float tmp = a[(x * n * p) + (i * p) + j];
          cout<<tmp<<" ";
        }
        cout<<'\n';
      }
    }*/

    cout << "completed!!";

    return 0;
}