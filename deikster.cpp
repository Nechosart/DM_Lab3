#include <iostream>
#include <climits>

using namespace std;

struct Edge {
    int vertex1, vertex2, weight;
};

struct Connection {
    int vertex, weight;
};

int* deikster(Edge *edges, int vertices_count, int edges_count, int vertex_main, int vertices_dist_parent[]) {
    bool* vertices_used = new bool[vertices_count];
    int* vertices_dist = new int[vertices_count];

    for (int i = 0; i < vertices_count; ++i) {
        vertices_used[i] = false;
        vertices_dist[i] = INT_MAX;
    }

    vertices_dist[vertex_main] = 0;

    
    int max_edges_per_vertex = vertices_count - 1;

    Connection *individual_edges = new Connection[vertices_count * max_edges_per_vertex];
    int *individual_edges_count = new int[vertices_count];

    for (int i = 0; i < vertices_count; ++i)
        individual_edges_count[i] = 0;

    for (int i = 0; i < edges_count; ++i) {

        individual_edges[edges[i].vertex1 * max_edges_per_vertex + 
            individual_edges_count[edges[i].vertex1]++] = {edges[i].vertex2, edges[i].weight};

        individual_edges[edges[i].vertex2 * max_edges_per_vertex +
            individual_edges_count[edges[i].vertex2]++] = {edges[i].vertex1, edges[i].weight};
    }


    while (true)
    {
        int vertex_found = -1;

        for (int i = 0; i < vertices_count; ++i)
            if (vertices_used[i] == false && (vertex_found == -1 || 
                vertices_dist[i] < vertices_dist[vertex_found]))
                vertex_found = i;
                

        if (vertex_found == -1 || vertices_dist[vertex_found] == INT_MAX)
            break;

        vertices_used[vertex_found] = true;

        for (int i = 0; i < individual_edges_count[vertex_found]; ++i) {
            int check_dist = vertices_dist[vertex_found] + individual_edges[vertex_found * max_edges_per_vertex + i].weight;
            int vertex2 = individual_edges[vertex_found * max_edges_per_vertex + i].vertex;

            if (vertices_used[vertex2] == false && check_dist < vertices_dist[vertex2]) {
                vertices_dist[vertex2] = check_dist;
                vertices_dist_parent[vertex2] = vertex_found;
            }
        }
    }
    
    delete[] vertices_used;
    delete[] individual_edges;
    delete[] individual_edges_count;

    return vertices_dist;
}


int get_vertex(int vertex, int *vertices, int vertices_count) {
    for (int i = 0; i < vertices_count; ++i)
        if (vertices[i] == vertex)
            return i;
    return -1;
}

string get_path(int vertices[], int vertices_dist_parent[], int vertex_start, int vertex_end) {
    string string_path = to_string(vertices[vertex_end]);

    int v = vertex_end;
    while (v != vertex_start) {
        v = vertices_dist_parent[v];
        string_path.insert(0, " -> ");
        string_path.insert(0, to_string(vertices[v]));
    } 

    return string_path;
}

int main() {
    int vertices_count, edges_count, vertex_start, vertex_end;
    printf("Введіть кількість вершин(0 - граф за замовчуванням): ");
    scanf("%d", &vertices_count);

    int vertices[100];
    Edge edges[1000];

    if (vertices_count == 0) {
        vertices_count = 30;
        edges_count = 5 * 5 + 4 * 6;

        for (int i = 0; i < vertices_count; ++i)
            vertices[i] = i + 1;

        int copy_weights[] = {
            8,4,6,1,1,
            2,1,7,7,5,
            1,4,3,6,2,
            3,7,1,3,5,
            4,2,7,7,3,

            4,5,3,2,1,8,
            3,3,1,7,7,1,
            4,2,3,5,8,8,
            7,1,3,4,3,1
        };

        for (int y = 0; y < 5; ++y)
            for (int x = 0; x < 5; ++x)
                edges[y * 5 + x] = Edge {y * 6 + x, y * 6 + x + 1, copy_weights[y * 5 + x]};

        for (int i = 0; i < 24; ++i)
            edges[25 + i] = Edge {i, i + 6, copy_weights[25 + i]};

        vertex_start = 0;
        vertex_end = 29;
    } 
    else if (vertices_count < 0) {
        return 0;
    } 
    else {
        printf("Введіть вершини: ");
        for (int i = 0; i < vertices_count; ++i)
            scanf("%d", &vertices[i]);

        printf("Введіть кількість ребер: ");
        scanf("%d", &edges_count);

        if (edges_count <= 0)
            return 0;

        int v;
        for (int i = 0; i < edges_count; ++i) {
            scanf("%d", &v); edges[i].vertex1 = get_vertex(v, vertices, vertices_count);
            scanf("%d", &v); edges[i].vertex2 = get_vertex(v, vertices, vertices_count);
            scanf("%d", &edges[i].weight);
        }

        printf("Введіть вершину з якої йти: ");
        scanf("%d", &v); vertex_start = get_vertex(v, vertices, vertices_count);
        
        printf("Введіть вершину до якої йти: ");
        scanf("%d", &v); vertex_end = get_vertex(v, vertices, vertices_count);
    }
    


    int *vertices_dist_parent = new int[vertices_count];
    int *vertices_dist = deikster(edges, vertices_count, edges_count, vertex_start, vertices_dist_parent);

    printf("Відстань від вершини %d до вершини %d = %d\n", vertices[vertex_start], vertices[vertex_end], vertices_dist[vertex_end]);
    printf("Шлях: %s\n", get_path(vertices, vertices_dist_parent, vertex_start, vertex_end).c_str());

    delete[] vertices_dist_parent;
    delete[] vertices_dist;

    return 0;
}
