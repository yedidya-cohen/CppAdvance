#ifndef EX5_GRAPH_H
#define EX5_GRAPH_H


#include <vector>
#include <iostream>
using namespace std;

class Graph {
    //this class represent the structur Graph using Matrix n*n
public:
    Graph();
    //the field are vector(on the stack), so default d'tor wil do
    ~Graph() = default;
    //no need copy c'tor, the default will call to copy c'tor of vector
    // add a vertex to the Graph
    void add_vertex(string& place);
    //delete a vertex from Graph
    void delete_vertex(string& place);
    //add an edge between vertexes
    void add_edge(string& source, string& dest, unsigned int w);
    //delete edge between 2 vertexes
    void delete_edge(string& source,string& dest);

    //on given 2 vertexes and edge, we update the weight
    void update_edge(string& source,string& dest, unsigned int w);
    //given vertex, return all the neighbors in 1 step.
    vector<string> get_neighbors(string& source) const;
    //return all the vertex that in one step can visit the given vertex
    vector<string> get_source(string& dest) const;

    //given vertex, return all the vertexes that the vertex can get there (not spesificly in one step)
    vector<string> get_connected(string& source) const;
    //given edge (vertex source and vertex dest) return the value of weight on this edge
    int get_weight(string& source,string& dest) const;
    //print the Graph to the ostream given
    friend ostream& operator<<(ostream& out,Graph& graph);
    //given string, check if this string is a vertex in graph. return bool
    bool is_exist(std::string &place) const;

private:
    //methods to scan the graph (only from 1 vertex, not the whole Graph) help with getConnected
    void dfs(vector<bool>& connected, vector<string>& name, int index) const;
    void bfs(vector<bool>& connected, vector<string>& name, int index) const;

    //function that check what is the index of given vertex (string convert to the location of this vertex)
    int find(std::string &place) const ; //-1 for null

    //will help to see if edge is exsist or not
    enum {empty = -1};
    //our fields, matrix is the spesific Graph and show the information, the vertexes represent as int
    vector<vector<int>> matrix;
    //names will be the convert from string to int and opposite (given string - which vertex?. return string from int)
    vector<string> names;
};



#endif //EX5_GRAPH_H
