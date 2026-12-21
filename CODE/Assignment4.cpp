#include <iostream>
#include <string>
#include <ctime>
using namespace std;
const int M=14, V=7, INF=1000000000;
string places[10]={"Haripur Central Hospital","University of Haripur","Haripur Main Bazaar","Khalabat Township","TMA Park Haripur","Haripur Bus Stand","Home of Mohsin Nazir","District Courts Haripur","Women and Children Hospital","Sports Complex Haripur"};
int keys[10]={23,36,49,62,75,88,1,14,27,40};
void banner(){time_t now=time(0);tm*t=localtime(&now);cout<<"================================================\nDATA STRUCTURES AND ALGORITHMS\nASSIGNMENT 4\nStudent Name : Mohsin Nazir\nRoll Number  : F24-0623\nDate/Time    : "<<(t?asctime(t):"Unavailable")<<"================================================\n";}
int hashKey(const string&s){int sum=0;for(char c:s)sum+=(unsigned char)c;return (sum+23)%M;}
struct HNode{string key;HNode*next;HNode(string s):key(s),next(NULL){}};
class Chaining{HNode*table[M];public:Chaining(){for(int i=0;i<M;i++)table[i]=NULL;}
 void insert(string s){int h=hashKey(s);HNode*n=new HNode(s);n->next=table[h];table[h]=n;}
 bool search(string s){for(HNode*p=table[hashKey(s)];p;p=p->next)if(p->key==s)return true;return false;}
 void erase(string s){int h=hashKey(s);HNode*p=table[h],*prev=NULL;while(p){if(p->key==s){if(prev)prev->next=p->next;else table[h]=p->next;delete p;cout<<"Deleted "<<s<<"\n";return;}prev=p;p=p->next;}cout<<"Key not found for deletion.\n";}
 void display(){for(int i=0;i<M;i++){cout<<i<<": ";for(HNode*p=table[i];p;p=p->next)cout<<p->key<<" -> ";cout<<"NULL\n";}}
};
class Probing{string t[M];bool used[M];public:Probing(){for(int i=0;i<M;i++)used[i]=false;}
 int insert(string s){int h=hashKey(s),coll=0;for(int k=0;k<M;k++){int j=(h+k)%M;if(!used[j]){t[j]=s;used[j]=true;cout<<s<<" => "<<j<<" (collisions "<<coll<<")\n";return coll;}coll++;}cout<<"Table full\n";return coll;}
 void display(){for(int i=0;i<M;i++)cout<<i<<": "<<(used[i]?t[i]:"EMPTY")<<"\n";}
};
struct BNode{int v;BNode*l,*r;BNode(int x):v(x),l(NULL),r(NULL){}};
class BST{BNode*root;BNode*add(BNode*p,int x){if(!p)return new BNode(x);if(x<p->v)p->l=add(p->l,x);else p->r=add(p->r,x);return p;}
 void in(BNode*p){if(p){in(p->l);cout<<p->v<<" ";in(p->r);}}void pre(BNode*p){if(p){cout<<p->v<<" ";pre(p->l);pre(p->r);}}void post(BNode*p){if(p){post(p->l);post(p->r);cout<<p->v<<" ";}}
 int ht(BNode*p){if(!p)return -1;int a=ht(p->l),b=ht(p->r);return 1+(a>b?a:b);}
 BNode*del(BNode*p,int x){if(!p)return NULL;if(x<p->v)p->l=del(p->l,x);else if(x>p->v)p->r=del(p->r,x);else{if(!p->l){BNode*q=p->r;delete p;return q;}if(!p->r){BNode*q=p->l;delete p;return q;}BNode*q=p->r;while(q->l)q=q->l;p->v=q->v;p->r=del(p->r,q->v);}return p;}
 public:BST():root(NULL){}void insert(int x){root=add(root,x);}void traversals(){cout<<"Inorder: ";in(root);cout<<"\nPreorder: ";pre(root);cout<<"\nPostorder: ";post(root);cout<<"\nHeight(edges): "<<ht(root)<<"\n";}
 bool search(int x){BNode*p=root;while(p){if(p->v==x)return true;p=x<p->v?p->l:p->r;}return false;}
 void minmax(){if(!root)return;BNode*p=root;while(p->l)p=p->l;cout<<"Minimum: "<<p->v<<"\n";p=root;while(p->r)p=p->r;cout<<"Maximum: "<<p->v<<"\n";}
 void deleteRoot(){if(root){int x=root->v;root=del(root,x);cout<<"Deleted original root "<<x<<"\n";}}
};
struct Edge{int to,w;};
Edge graph[7][7];int deg[7]={0};
void addEdge(int a,int b,int w){graph[a][deg[a]++]={b,w};graph[b][deg[b]++]={a,w};}
void showGraph(){for(int i=0;i<V;i++){cout<<i<<": ";for(int j=0;j<deg[i];j++)cout<<graph[i][j].to<<"("<<graph[i][j].w<<"km) ";cout<<"\n";}}
void bfs(int s){bool vis[V]={};int q[100],f=0,r=0;q[r++]=s;vis[s]=true;cout<<"BFS: ";while(f<r){int u=q[f++];cout<<u<<" ";for(int j=0;j<deg[u];j++){int v=graph[u][j].to;if(!vis[v])vis[v]=true,q[r++]=v;}}cout<<"\n";}
void dfsVisit(int u,bool vis[]){vis[u]=true;cout<<u<<" ";for(int j=0;j<deg[u];j++)if(!vis[graph[u][j].to])dfsVisit(graph[u][j].to,vis);}
void dfs(int s){bool vis[V]={};cout<<"DFS: ";dfsVisit(s,vis);cout<<"\n";}
struct HeapItem{int d,v;};class MinHeap{HeapItem a[500];int n;
 bool less(HeapItem x,HeapItem y){return x.d<y.d||(x.d==y.d&&x.v<y.v);}
 public:MinHeap():n(0){}bool empty(){return n==0;}void display(){cout<<"Heap: ";for(int i=0;i<n;i++)cout<<"("<<a[i].d<<","<<a[i].v<<") ";cout<<"\n";}
 void insert(int d,int v){int i=n++;a[i]={d,v};while(i>0){int p=(i-1)/2;if(!less(a[i],a[p]))break;HeapItem t=a[i];a[i]=a[p];a[p]=t;i=p;}}
 HeapItem extractMin(){HeapItem z=a[0];a[0]=a[--n];int i=0;while(true){int l=2*i+1,r=2*i+2,s=i;if(l<n&&less(a[l],a[s]))s=l;if(r<n&&less(a[r],a[s]))s=r;if(s==i)break;HeapItem t=a[i];a[i]=a[s];a[s]=t;i=s;}return z;}
};
void dijkstra(int s,int dest){int d[V],pred[V];bool done[V]={};for(int i=0;i<V;i++)d[i]=INF,pred[i]=-1;d[s]=0;MinHeap h;h.insert(0,s);int shown=0;
 while(!h.empty()){HeapItem x=h.extractMin();if(shown<5){cout<<"Successful heap operation "<<shown+1<<" (extractMin): ";h.display();shown++;}
 if(x.d!=d[x.v]||done[x.v])continue;done[x.v]=true;
 for(int j=0;j<deg[x.v];j++){int v=graph[x.v][j].to,w=graph[x.v][j].w;if(d[x.v]+w<d[v]){d[v]=d[x.v]+w;pred[v]=x.v;h.insert(d[v],v);if(shown<5){cout<<"Successful heap operation "<<shown+1<<" (insert "<<v<<"): ";h.display();shown++;}}}}
 for(int i=0;i<V;i++)cout<<"Distance to vertex "<<i<<": "<<(d[i]==INF?-1:d[i])<<" km\n";
 cout<<"Path "<<s<<" to "<<dest<<": ";if(d[dest]==INF){cout<<"unreachable\n";return;}int path[V],n=0;for(int v=dest;v!=-1;v=pred[v])path[n++]=v;for(int i=n-1;i>=0;i--)cout<<path[i]<<(i?" -> ":"");cout<<"\nTotal: "<<d[dest]<<" km\n";}
int main(){banner();
 cout<<"\n--- HASHING ---\n";Chaining c;Probing p;string home="Home of Mohsin Nazir";
 for(int i=0;i<10;i++){c.insert(places[i]);p.insert(places[i]);}
 c.insert(home);p.insert(home);cout<<"Chaining table:\n";c.display();cout<<"Linear probing table:\n";p.display();
 cout<<"Search existing: "<<c.search(places[1])<<"\nSearch missing: "<<c.search("Nonexistent Place")<<"\n";c.erase(places[2]);cout<<"Load factor: "<<11.0/M<<"\n";
 cout<<"\n--- BST ---\n";BST tree;for(int i=0;i<10;i++){cout<<keys[i]<<" ";tree.insert(keys[i]);}cout<<"\n";tree.traversals();tree.minmax();cout<<"Search key_5 ("<<keys[5]<<"): "<<(tree.search(keys[5])?"Found":"Not found")<<"\n";tree.deleteRoot();tree.traversals();
 cout<<"\n--- GRAPH / BFS / DFS ---\n";
 // Example connected graph; replace these weights with measured Google Maps road distances before final submission.
 addEdge(0,1,3);addEdge(0,2,4);addEdge(0,3,6);addEdge(1,2,2);addEdge(1,4,5);addEdge(2,3,3);addEdge(2,4,4);addEdge(3,5,5);addEdge(4,5,3);addEdge(4,6,6);addEdge(5,6,4);
 showGraph();bfs(2);dfs(2);
 cout<<"\n--- DIJKSTRA ---\n";dijkstra(2,5);
 cout<<"\n--- TOPOLOGICAL SORT / CYCLE ---\n";
 const int C=6;int adj[C][C]={};int indeg[C]={};int edges[][2]={{0,1},{0,2},{1,3},{2,3},{2,4},{3,5},{4,5}};
 int E=7;for(int i=0;i<E;i++)adj[edges[i][0]][edges[i][1]]=1,indeg[edges[i][1]]++;
 int q[20],f=0,r=0;for(int i=0;i<C;i++)if(indeg[i]==0)q[r++]=i;int count=0;cout<<"Topological order: ";
 while(f<r){int u=q[f++];cout<<u<<" ";count++;for(int v=0;v<C;v++)if(adj[u][v]&&--indeg[v]==0)q[r++]=v;}cout<<"\nCycle? "<<(count<C?"Yes":"No")<<"\n";
 adj[1][3]=0;adj[3][1]=1;for(int i=0;i<C;i++)indeg[i]=0;for(int i=0;i<C;i++)for(int j=0;j<C;j++)if(adj[i][j])indeg[j]++;
 f=r=count=0;for(int i=0;i<C;i++)if(indeg[i]==0)q[r++]=i;while(f<r){int u=q[f++];count++;for(int v=0;v<C;v++)if(adj[u][v]&&--indeg[v]==0)q[r++]=v;}
 cout<<"After adding reverse edge 3->1, cycle? "<<(count<C?"Yes":"No")<<"\n";return 0;}
