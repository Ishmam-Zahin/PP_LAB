% % writefile phone.cu
#include <bits/stdc++.h>
#include <cuda.h>

    using namespace std;

struct Contact
{
    char *name;
    char *phone;
};

void processLine(string line, Contact &contact)
{
    bool start = false;
    string tmp = "", name, phone;
    int ct = 0;
    for (int i = 0; i < line.size(); i++)
    {
        if (line[i] == '\"')
        {
            if (start)
            {
                if (ct == 0)
                {
                    name = tmp;
                }
                else
                {
                    phone = tmp;
                }
                tmp = "";
                ct++;
            }
            start = !start;
        }
        else if (start)
        {
            tmp.push_back(line[i]);
        }
    }
    contact.name = new char[name.size() + 1];
    contact.phone = new char[phone.size() + 1];
    strcpy(contact.name, name.c_str());
    strcpy(contact.phone, phone.c_str());
}

void readFiles(char **&fileNames, int &n, Contact *&contacts, int &nC)
{
    vector<string> tmp;
    for (int i = 0; i < n; i++)
    {
        ifstream file(fileNames[i]);
        if (!file.is_open())
        {
            cout << "Error opening file" << endl;
            continue;
        }
        else
        {
            string line;
            while (getline(file, line))
            {
                if (!line.empty())
                {
                    tmp.push_back(line);
                }
            }
        }
    }
    nC = tmp.size();
    contacts = new Contact[nC];

    for (int i = 0; i < nC; i++)
    {
        processLine(tmp[i], contacts[i]);
    }
}

__device__ bool check(char *name, char *query)
{
    bool ans = false;
    for (int i = 0; name[i] != '\0'; i++)
    {
        bool flag = true;
        for (int j = 0; query[j] != '\0'; j++)
        {
            if (name[i + j] != query[j])
            {
                flag = false;
                break;
            }
        }
        if (flag)
        {
            ans = true;
            break;
        }
    }
    return ans;
}

__global__ void mykernel(Contact *contacts, int nC, char *query)
{
    int idx = threadIdx.x;
    if (check(contacts[idx].name, query))
    {
        printf("%s %s\n", contacts[idx].name, contacts[idx].phone);
    }
}

int main(int argc, char const *argv[])
{
    int nF = argc - 2;
    char **fileNames = new char *[nF];
    for (int i = 0; i < nF; i++)
    {
        fileNames[i] = new char[strlen(argv[i + 1]) + 1];
        strcpy(fileNames[i], argv[i + 1]);
    }
    Contact *contacts;
    int nC;
    readFiles(fileNames, nF, contacts, nC);
    char *query = new char[strlen(argv[argc - 1]) + 1];
    strcpy(query, argv[argc - 1]);

    Contact *d_contacts, *tmp = new Contact[nC];
    char *d_query;
    cudaMalloc(&d_query, strlen(query) + 1);
    cudaMemcpy(d_query, query, strlen(query) + 1, cudaMemcpyHostToDevice);
    for (int i = 0; i < nC; i++)
    {
        cudaMalloc(&tmp[i].name, strlen(contacts[i].name) + 1);
        cudaMalloc(&tmp[i].phone, strlen(contacts[i].phone) + 1);
        cudaMemcpy(tmp[i].name, contacts[i].name, strlen(contacts[i].name) + 1, cudaMemcpyHostToDevice);
        cudaMemcpy(tmp[i].phone, contacts[i].phone, strlen(contacts[i].phone) + 1, cudaMemcpyHostToDevice);
    }
    cudaMalloc(&d_contacts, nC * sizeof(Contact));
    cudaMemcpy(d_contacts, tmp, nC * sizeof(Contact), cudaMemcpyHostToDevice);

    mykernel<<<1, nC>>>(d_contacts, nC, d_query);
    cudaDeviceSynchronize();

    return 0;
}