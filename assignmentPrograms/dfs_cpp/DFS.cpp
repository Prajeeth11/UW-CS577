#include <iostream>
#include <vector>
#include <unordered_map>
#include <sstream>
using namespace std;

void dfs(unordered_map<string,vector<string>>& adjList, string node, unordered_map<string,bool>& visited, vector<string>& result){
    visited[node] = true;
    result.push_back(node);

    for(string neighbor : adjList[node]){
        if(!visited[neighbor]){
            dfs(adjList, neighbor, visited, result);
        }
    }
}
int main() {
    int t;
    cin>>t;

    while(t--){
        int n;
        cin>>n;
        cin.ignore();

        unordered_map<string,vector<string>> adjList;
        vector<string> nodeOrder;

        for(int i=0;i<n;i++){
            string line;
            getline(cin,line);
            
            stringstream ss(line);
            string startNode;
            ss >> startNode;
            nodeOrder.push_back(startNode);

            string neighbor;
            while(ss >> neighbor){
            adjList[startNode].push_back(neighbor);
            }
        }

        unordered_map<string,bool> visited;
        vector<string> result;
        for(const string& node : nodeOrder){
            if(!visited[node]){
                dfs(adjList, node, visited, result);
            }
        }

        for(int i=0;i<result.size();i++){
            cout<<result[i];
            if(i != result.size()-1){
                cout<<" ";
            }
        }
        cout<<endl;
    }
    return 0;
}