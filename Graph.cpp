#include "Graph.h"


Graph::Graph():matrix(),names() {}

void Graph::add_vertex(string& place) {
    //check if exists, if exist do not add
    if (find(place)!=empty) { return;}
    // add new column
    names.push_back(place);
    std::vector<int> newRow;
    // add new-row
    for (size_t i = 0; i < names.size(); ++i) {newRow.push_back(empty);}
    matrix.push_back(newRow);
    // add new-colum for each vector
    for (size_t i = 0; i <names.size()-1 ; ++i) {
        matrix[i].push_back(empty);
    }//for

}

void Graph::delete_vertex(std::string &place) {
    // checks if exists, if so nothing
    int index = find(place);
    if(index==empty) return;

    //delete column
    matrix.erase(matrix.begin() + index);
    names.erase(names.begin() + index);

    // delete row
    int size = matrix[0].size();
    for (int i = 0; i < size; ++i) {matrix[i].erase(matrix[i].begin() + index);}

}

void Graph::add_edge(std::string &source, std::string &dest, unsigned int w) {
    // checks if exists source and destination
    int index_source = find(source), index_dest = find(dest);
    if (index_source == empty || index_dest== empty || index_source==index_dest) { return;}
    // if exists add the weight
    matrix[index_source][index_dest] = w;
}

void Graph::delete_edge(std::string &source, std::string &dest) {
    // checks if exists source and destination
    int index_source = find(source), index_dest = find(dest);
    if (index_source == empty || index_dest== empty || index_source==index_dest) { return;}
    // if exists set default (-1 for non exist)
    matrix[index_source][index_dest] = empty;
}

void Graph::update_edge(std::string &source, std::string &dest, unsigned int w) {
    // does the same thing as add_edge
    add_edge(source, dest, w);
}

int Graph::get_weight(std::string &source, std::string &dest) const {
    // check if exists
    int index_source = find(source), index_dest = find(dest);
    if (index_source == empty || index_dest== empty) { return empty;}
    // if so return the weight
    return matrix[index_source][index_dest];
}

vector<string> Graph::get_neighbors(std::string &source) const {
    vector<string> neighbors;
    // looks for the source index
    int index = find(source);
    // loop on row too check where there is a non default value
    for (size_t i = 0; i < matrix[index].size(); ++i) {
        // adds to target vector if not default
        if (matrix[index][i] != empty) {neighbors.push_back(names[i]);}
    }//for
    return neighbors;
}

vector<string> Graph::get_source(std::string &dest) const{
    vector<string> neighbors;
    // looks for the source index
    int index = find(dest);
    // loop on column too check where there is a non default value
    for (size_t i = 0; i <matrix.size() ; ++i) {
        // adds to target vector if not default
        if (matrix[i][index] != empty) {neighbors.push_back(names[i]);}
    }//for
    return neighbors;
}

vector<string> Graph::get_connected(std::string &source) const{
    // visit to save where we have checked already
    vector<bool> visit(matrix.size(), false);
    // saves the names of the connected cities
    vector<string> connected{};
    // find the source
    int index = find(source);
    // if source exist, do a bfs to find connected cities
    if (index != -1) {bfs(visit, connected, index);}
    return connected;
}

void Graph::dfs(vector<bool>& is_visit, vector<string>& res,  int index) const {
    // mark the city we are going to check as visited
    is_visit[index] = true;
    // push to result vector to save all connected vectors
    res.push_back(names[index]);
    // loop on the matrix to check if we can travel from point a to any point
    for (size_t i = 0; i < matrix.size(); ++i) {
        if(is_visit[i] == false && matrix[index][i] != empty){
            // recursive call
            dfs(is_visit,res, i);
        }
    }//for
}

void Graph::bfs(vector<bool>& is_visit, vector<string>& res, int index) const{
    vector<int> q;
    // mark the city we are going to check as visited
    is_visit[index] = true;
    // push to 'queue' - a queue for cities' neighbors we need to check
    q.push_back(index);
    while(!q.empty()){
        // get the first in the queue
        int source = q[0];
        // add to resulet vector
        res.push_back(names[source]);
        // delete from the queue
        q.erase(q.begin());
        // loops on connected  cities to the source
        for(size_t i=0; i<matrix.size(); ++i){
            // if there is a connection and not already visited
            if(matrix[source][i] != empty && !is_visit[i]){
                // adds to queue and mark as visited
                q.push_back(i);
                is_visit[i] = true;
             }
        }//for
    }//while
}

ostream& operator<<(ostream& out,Graph& graph){
    //we print each vertex and then the neighbors to the vertex
    for (size_t i = 0; i <graph.names.size() ; ++i) {
        out<<graph.names[i] << ": ";
        vector<string> temp = graph.get_neighbors(graph.names[i]);
        for (string s: temp) {out << s << " ";}
        out << "\n";
    }
    return out;
}

int Graph::find(std::string &place) const{
    //check to see if the string in the vector of names, if yes will return the index, which is the vertex in the Graph
    //else, return -1
    for (size_t i = 0; i <names.size() ; ++i) {
        if (names[i]==place) { return i; }
    }
    return -1;
}

bool Graph::is_exist(string &place) const{
    //return true if the string is in Graph, else return false
    return find(place) != -1;
}

