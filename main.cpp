#include<iostream>
#include<string>
#include<vector>
#include<unordered_map>
#include<algorithm>
#include<queue>

using namespace std;
long long globalTime = 0;

struct Node{
    string content;
    long long timestamp;
    Node* left;
    Node* right;
    int height;
    Node(string k, long long t){
        content = k;
        timestamp = t;
        left = right = nullptr;
        height = 0;
    }
};
int get_Height(Node* N){ return N ? N->height : -1;}
int get_Balance(Node* N){ return N ? get_Height(N->left) - get_Height(N->right) : 0; }
Node* right_Rotate(Node* N){
    Node* newRoot = N->left;
    Node* T2 = newRoot->right;
    newRoot->right = N;
    N->left = T2;
    N->height = max(get_Height(N->left) , get_Height(N->right)) + 1;
    newRoot->height = max(get_Height(newRoot->left), get_Height(newRoot->right)) + 1;
    return newRoot;
}
Node* left_Rotate(Node* N){
    Node* newRoot = N->right;
    Node* T2 = newRoot->left;
    newRoot->left = N;
    N->right = T2;
    N->height = max(get_Height(N->left) , get_Height(N->right)) + 1;
    newRoot->height = max(get_Height(newRoot->left), get_Height(newRoot->right)) + 1; 
    return newRoot;
}
class AVL{
    Node* root;
    int cur_size;
    Node* insert_helper(Node* N, string content, long long time){
        if(N == nullptr){
            Node* node = new Node(content, time);
            cur_size++;
            return node;
        }
        if(time == N->timestamp) return N;
        else if(time < N->timestamp){
            N->left = insert_helper(N->left, content, time);
        }
        else{
            N->right = insert_helper(N->right, content, time);
        }
        N->height = max(get_Height(N->left) , get_Height(N->right)) + 1;
        int balance = get_Balance(N);
        if(balance > 1 && time < N->left->timestamp ) return right_Rotate(N);
        else if(balance < -1 && time > N->right->timestamp ) return left_Rotate(N);
        else if(balance > 1 && time > N->left->timestamp){
            N->left = left_Rotate(N->left);
            return right_Rotate(N);
        }
        else if(balance < -1 && time < N->right->timestamp ){
            N->right = right_Rotate(N->right);
            return left_Rotate(N);
        }
        return N;
    }
    void delete_h(Node* N){
        if(N == nullptr) return;
        delete_h(N->left);
        delete_h(N->right);
        delete N;
    }
    void inorder_Helper(Node* N, vector<pair<string, long long>>& jk){
        if(!N) return;
        inorder_Helper(N->left, jk);
        jk.push_back({N->content, N->timestamp});
        inorder_Helper(N->right, jk);
    }
    public:
    AVL(){
        root = nullptr;
        cur_size = 0;
    }
    ~AVL(){
        delete_h(root);
        root = nullptr;
    }
    int size(){
        return cur_size;
    }
    void insert(string k, long long t){
        root = insert_helper(root, k, t);
    }
    vector<pair<string, long long>> inorder(){
        vector<pair<string, long long>> jk;
        inorder_Helper(root, jk);
        return jk;
    }
};
   

struct vertex{
    string username;
    AVL post;
    unordered_map<string, int> neighbours;
    vertex(string A){
        transform(A.begin(), A.end(), A.begin(), ::tolower);
        username = A;
    }
};

class graph{
    vector<vertex> num;
    unordered_map<string, int> usernameToIndex;;
    int n;
    public:
    graph(int k){
        n = k;
    }
    void ADD_USER(string username){
        transform(username.begin(), username.end(), username.begin(), ::tolower);
        if(usernameToIndex.find(username) != usernameToIndex.end()){
            cout<<"USER already exists\n";
            return;
        }
        vertex v(username);
        num.push_back(v);
        usernameToIndex[username] = num.size() - 1;
    }
    void ADD_FRIEND(string username1, string username2){
        transform(username1.begin(), username1.end(), username1.begin(), ::tolower);
        transform(username2.begin(), username2.end(), username2.begin(), ::tolower);
        if(username1 == username2){
            cout << "Cannot friend yourself\n";
            return;
        }
        if (usernameToIndex.find(username1) == usernameToIndex.end() || usernameToIndex.find(username2) == usernameToIndex.end()) {
            cout << "User not found\n";
            return;
        }
        int x = usernameToIndex[username1];
        int y = usernameToIndex[username2];
        if(num[x].neighbours.find(username2) == num[x].neighbours.end())
            num[x].neighbours.insert({username2, 0});
        else{
            cout<<"Friend already exists\n";
            return;
        }
        if(num[y].neighbours.find(username1) == num[y].neighbours.end())
            num[y].neighbours.insert({username1, 0});
        else{
            cout<<"Friend already exists\n";
            return;
        }
    }
    void LIST_FRIENDS(string username){
        transform(username.begin(), username.end(), username.begin(), ::tolower);
        if(usernameToIndex.find(username) == usernameToIndex.end()){
            cout << "User not found\n";
            return;
        }
        int i = usernameToIndex[username];
        vector<string> f;
        f.reserve(num[i].neighbours.size());
        for (auto &p : num[i].neighbours) {
            f.push_back(p.first); 
        }
        if(f.empty()) {
            cout<<"No friends exist\n";
            return;
        }
        sort(f.begin(), f.end());
        for (string s : f) cout << s << endl;
    }
    int DEGREES_OF_SEPARATION(string username1, string username2){
        transform(username1.begin(), username1.end(), username1.begin(), ::tolower);
        transform(username2.begin(), username2.end(), username2.begin(), ::tolower);
        if(username1 == username2) return 0;
        if (usernameToIndex.find(username1) == usernameToIndex.end() || usernameToIndex.find(username2) == usernameToIndex.end()) {
            return -1;
        }
        int s = usernameToIndex[username1];
        vector<int> dist(num.size(), -1);
        queue<int> q;
        vector<int> status(num.size(),0);
        q.push(s);
        status[s] = 1;
        dist[s] = 0;
        while(!q.empty()){
            int n = q.front();
            q.pop();
            for(auto& neighbour : num[n].neighbours){
                int h = usernameToIndex[neighbour.first];
                if(status[h] == 0){
                    q.push(h);
                    status[h] = 1;
                    dist[h] = dist[n] + 1;
                    if(neighbour.first == username2){
                        return dist[h];
                    }
                }
            }
        }   
        return -1;
    } 
    void SUGGEST_FRIENDS(string username, int N){
        transform(username.begin(), username.end(), username.begin(), ::tolower);
        if(N <= 0) {
            cout<<"invalid number\n";
            return;
        }
        if(usernameToIndex.find(username) == usernameToIndex.end()){
            cout << "User not found\n";
            return;
        }
        int i = usernameToIndex[username];
        unordered_map<string, int> mutualCount;
        for (auto& friendName : num[i].neighbours) {
            int friendIndex = usernameToIndex[friendName.first];
            for (auto& fof : num[friendIndex].neighbours) {
                if (fof.first == username) continue; // Skip self
                if (num[i].neighbours.find(fof.first) != num[i].neighbours.end())
                    continue;
                mutualCount[fof.first]++; 
            }
        }
        vector<pair<string, int>> candidates(mutualCount.begin(), mutualCount.end());
        sort(candidates.begin(), candidates.end(), [](auto &a, auto &b) {
            if (a.second != b.second) return a.second > b.second; 
            return a.first < b.first;   
        });
        int printed = 0;
        for (auto &p : candidates) {
            if (printed >= N) break;
            cout << p.first << endl;
            printed++;
        }
        if (printed == 0) cout << "None\n";
    }
    void ADD_POST(string username, string post_content){
        transform(username.begin(), username.end(), username.begin(), ::tolower);
        if(usernameToIndex.find(username) == usernameToIndex.end()){
            cout << "User not found\n";
            return;
        }
        int i = usernameToIndex[username];
        num[i].post.insert(post_content, ++globalTime);
    } 
    void OUTPUT_POSTS(string username, int N){
        if(N == 0 || N < -1) {
            cout<<"Invalid value of N\n";
            return;
        }
        transform(username.begin(), username.end(), username.begin(), ::tolower);
        if(usernameToIndex.find(username) == usernameToIndex.end()){
            cout << "User not found\n";
            return;
        }
        int i = usernameToIndex[username];
        vector<pair<string, long long>> allPosts = num[i].post.inorder();
        int total = allPosts.size();
        if(total == 0){
            cout << "No posts\n";
            return;
        }
        int count = (N == -1 || N > total) ? total : N;
        for (int j = total - 1; j >= total - count; j--) {
            cout << allPosts[j].first << "\n";
        }    
    } 
};
int main(){
    ios::sync_with_stdio(false);
    cin.tie(&cout);
    graph G(0);
    string cmd;
    while(cin >> cmd){
        if(cmd == "ADD_USER"){
            string user; 
            cin >> user;
            G.ADD_USER(user);
        }
        else if(cmd == "ADD_FRIEND"){
            string u1, u2; 
            cin >> u1 >> u2;
            G.ADD_FRIEND(u1, u2);
        }
        else if(cmd == "LIST_FRIENDS"){
            string user; 
            cin >> user;
            G.LIST_FRIENDS(user);
        }
        else if(cmd == "SUGGEST_FRIENDS"){
            string user; int N; 
            cin >> user >> N;
            G.SUGGEST_FRIENDS(user, N);
        }
        else if(cmd == "DEGREES_OF_SEPARATION"){
            string u1, u2; 
            cin>>u1>>u2;
            cout<<G.DEGREES_OF_SEPARATION(u1, u2)<<"\n";
        }
        else if(cmd == "ADD_POST"){
            string user; 
            cin>>user;
            string content;
            cin>>ws;
            getline(cin, content);
            int first = content.find('"');
            int last = content.rfind('"');
            if(first != string::npos && last != string::npos && last > first)
                content = content.substr(first + 1, last - first - 1);
            G.ADD_POST(user, content);
        }
        else if(cmd == "OUTPUT_POSTS"){
            string user;
            int N; 
            cin>>user>>N;
            G.OUTPUT_POSTS(user, N);
        }
    }
    return 0;
}