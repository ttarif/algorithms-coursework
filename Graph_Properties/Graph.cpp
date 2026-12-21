#include "Graph.h"

Graph::Graph(const char* const & edgelist_csv_fn) {
    // TODO
    ifstream file(edgelist_csv_fn); // open the file
    g = unordered_map<string, unordered_map<string,double>>();
    while(getline(file, line)) { // read one line from the file
        istringstream ss(line);      // create istringstream of current line      
        getline(ss, u, ',');     // store first column in "u"
        node.push_back(u); // store nodes for nodes fxn
        nod.push_back(u); // store nodes for # neighbors fxn      
        getline(ss, v, ',');    // store second column in "v"
        node.push_back(v); // store nodes for nodes fxn
        nod.push_back(v); // store nodes for # neighbors fxn     
        getline(ss, w, '\n');    // store third column column in "w"
        wval = stod(w); // convert string -> double
        f[u][v] = wval; // store in map
        f[v][u] = wval; // store in map
        g[u][v] = wval; // store in map
        g[v][u] = wval; // store in map
        numedge++; // increment # of nodes
    }
    file.close(); // close file
}

unsigned int Graph::num_nodes() {
    // return # of nodes
    unsigned int numnode = node.size();
    return numnode;
}

vector<string> Graph::nodes() {
    // return node labels(no duplicates)
    sort(node.begin(), node.end());
    node.erase(unique(node.begin(), node.end()), node.end());
    return node;
}

unsigned int Graph::num_edges() {
    // return # of edges
    return --numedge;
}

unsigned int Graph::num_neighbors(string const & node_label) {
    // return # of neighbors per node
    unsigned int numneighbors = count(nod.begin(), nod.end(), node_label);
    return numneighbors;
}

double Graph::edge_weight(string const & u_label, string const & v_label) {
    // return edge weight
    if(g[u_label].find(v_label) == g[u_label].end()) {
        return -1;
    }
    double edgeWeight = g[u_label][v_label];
    return edgeWeight;
}
vector<string> Graph::neighbors(string const & node_label) {
    // return string with neighbors
    vector<string> n;
    for(auto iter = g[node_label].begin(); iter != g[node_label].end(); ++iter) {
       n.push_back(iter->first);
    }
    return n;
}

vector<string> Graph::shortest_path_unweighted(string const & start_label, string const & end_label) {
    // TODO
    vector<string> spu;
    vector<string> empty;
    queue<string> q;
    unordered_set<string> vis = unordered_set<string>();

    if(start_label == end_label) {
        spu.push_back(start_label);
        return spu;
    }
    if(g[start_label].find(end_label) != g[start_label].end()) {
        spu.push_back(start_label);
        spu.push_back(end_label);
        return spu;
    }
    spu.push_back(start_label);
    q.push(start_label);
    while(!q.empty()) {
        string s = q.front();
        q.pop();
        for(auto it = neighbors(s).begin(); it != neighbors(s).end(); ++it ) {
            if(*it == end_label) {
            spu.push_back(*it);
            return spu;
            }
            spu.push_back(*it);
            if(vis.find(*it) == vis.end()) {
                vis.insert(*it);
                q.push(*it);
            }
        }
       return empty; 
    }
    /**for(auto it = g[start_label].begin(); it != g[start_label].end(); ++it) {
        if(it->first == end_label) {
            spu.push_back(it->first);
            return spu;
        }
        if(f[it->first].find(end_label) != f[it->first].end()) {
            spu.push_back(it->first);
            spu.push_back(end_label);
            return spu;
        }
    }
    */
    return empty;
}

vector<tuple<string,string,double>> Graph::shortest_path_weighted(string const & start_label, string const & end_label) {
    // TODO
    /**vector<tuple<string,string,double>> spw;
    priority_queue<tuple<string,double>, vector<tuple<string,double>>, overwriteQueue> pq;
    if(start_label == end_label) {
        spw.push_back({start_label, end_label, -1});
        return spw;
    }
    unordered_map<string, double> dist;
    unordered_map<string, bool> done;
    unordered_map<string, string> prev;
    for(auto x:g) {
        dist[x.first] = -1;
        prev[x.first] = nullptr;
        done[x.first] = false;
    }
    dist[start_label] = 0;
    pq.push({nullptr, start_label, dist[start_label]});
    /while(!pq.empty()) {
        string p = pq.top().get<2>;
        pq.pop();
        if(done[p]) {
            continue;
        }
        done[p] = true;
        for(auto it:g[p]) {
        string s = it.first; 
        int d = it.second;  

        if(dist[p] + d < dist[s]) {
            dist[s] = dist[p] + d;
            pq.push({dist[s] * inf, s});
        }   
        }
    }
    return spw;
    */
}

vector<vector<string>> Graph::connected_components(double const & threshold) {
    // TODO
    vector<vector<string>> c_components;

    return c_components;
}

double Graph::smallest_connecting_threshold(string const & start_label, string const & end_label) {
    // TODO
    double sc_threshold = 0.0;

    return sc_threshold;
}
