#include <iostream>
#include <string>
using namespace std;

#define INF 9999   // infinity (no direct flight)
#define MAX 10     // maximum number of airports

int main() {
    int n;
    cout << "Enter number of airports: ";
    cin >> n;
    
    string airport[MAX];  // store airport names
    cout << "\nEnter names of airports:\n";
    for (int i = 0; i < n; i++) {
        cout << "Airport " << i << ": ";
        cin >> airport[i];
    }
    
    int cost[MAX][MAX];  // flight cost matrix
    cout << "\nEnter flight cost matrix (use 9999 if no direct flight):\n";
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            cin >> cost[i][j];
    
    int source;
    cout << "\nEnter source airport index (0 to " << n - 1 << "): ";
    cin >> source;
    
    int dist[MAX], visited[MAX];
    
    // Initialize distances and visited status
    for (int i = 0; i < n; i++) {
        dist[i] = cost[source][i];
        visited[i] = 0;
    }
    dist[source] = 0;
    visited[source] = 1;
    
    // Dijkstra's Algorithm - FIXED: should iterate n-1 times, not n-2
    for (int count = 1; count < n; count++) {
        int minDist = INF, nextNode = -1;
        
        // Find nearest unvisited node
        for (int i = 0; i < n; i++) {
            if (!visited[i] && dist[i] < minDist) {
                minDist = dist[i];
                nextNode = i;
            }
        }
        
        if (nextNode == -1) break;
        
        visited[nextNode] = 1;
        
        // Update distances
        for (int i = 0; i < n; i++) {
            if (!visited[i] && cost[nextNode][i] != INF &&
                dist[nextNode] != INF &&  // ADDED: check if nextNode is reachable
                dist[nextNode] + cost[nextNode][i] < dist[i]) {
                dist[i] = dist[nextNode] + cost[nextNode][i];
            }
        }
    }
    
    // Display results
    cout << "\n--- Shortest Route from " << airport[source] << " ---\n";
    for (int i = 0; i < n; i++) {
        cout << "To " << airport[i] << " : ";
        if (dist[i] == INF)
            cout << "No route\n";
        else
            cout << dist[i] << " units\n";
    }
    
    cout << "\n--- End of Program ---\n";
    return 0;
}
