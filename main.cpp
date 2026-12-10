#include <iostream>
#include<map>
#include<set>
#include<string>
#include<vector>
#include<fstream>
using namespace std;
map<string,int>color;
map<string, set<string>> graph;
vector<string>days={"Saturday","Sunday","Monday","Tuesday","wednesday"};
void addEdge(const string& a, const string& b){
graph[a].insert(b);
graph[b].insert(a);
}
 void colorGraph(){
    for(auto&p:graph){
        set<int>used;

        for(auto& neighbor:p.second){
if(color.count(neighbor)){
 used.insert(color[neighbor]);
}
        }
        int c=0;
        while (used.count(c)){
            c++;
        }
            color[p.first]=c;

    }

 }
void exportDot() {
    ofstream f("graph.dot");
    vector<string> colors = {"lightblue", "lightgreen", "salmon", "gold", "violet"};

    f << "graph G {\n";
    for (auto& p : color) {
        f << "  \"" << p.first << "\" [style=filled, fillcolor="
          << colors[p.second] << "];\n";
    }
    for (auto& p : graph) {
        for (auto& n : p.second) {
            if (p.first < n) {   // عشان كل ضلع يتكتب مرة واحدة
                f << "  \"" << p.first << "\" -- \"" << n << "\";\n";
            }
        }
    }
    f << "}\n";
}
int main()
{
    addEdge("Calculus","Linear");
    addEdge("Linear","Discrete");
    addEdge("Discrete","Programming");
    addEdge("Human Rights","Programming");
    addEdge("Intro CS","Calculus");

    for(auto&p:graph){
        cout<<p.first<<"-->";
        for(auto&neighbor:p.second){
            cout<<neighbor<<" ";
        }
        cout<<endl;

    }
colorGraph();
for(auto&p:color){
if(p.second<days.size())

cout<<p.first<<" : "<<days[p.second]<<endl;

}
exportDot();
return 0;
}

