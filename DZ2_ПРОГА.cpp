//Домашнее задание
#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <stdexcept>
using namespace std;

// Узел связного списка
struct Node { string value; Node *next, *prev; Node(string v): value(v), next(nullptr), prev(nullptr) {} };
class List {
    Node *head = nullptr, *tail = nullptr;
    int n = 0;
    bool circular() const { return type >= 3; }
    bool doubly() const { return type % 2 == 0; }
    // Восстанавливаем связи на границах списка.
    void links() { if(head) { head->prev = doubly() && circular() ? tail : nullptr; tail->next = circular() ? head : nullptr; } }
public:
    int type = 1;
    List() = default;
    List(const List&) = delete;
    List& operator=(const List&) = delete;
    ~List() { clear(); }
    bool empty() const { return n == 0; }
    void add(const string& v) {
        Node* p = new Node(v);
        if(tail) { tail->next = p; if(doubly()) p->prev = tail; } else head = p;
        tail = p; ++n; links();
    }
    void clear() { if(tail) tail->next = nullptr; while(head) { Node* p = head; head = head->next; delete p; } tail = nullptr; n = 0; }
    void print() const { Node* p = head; for(int i=0;i<n;++i,p=p->next) cout << (i?" -> ":"") << p->value; if(empty()) cout << "Empty"; cout << '\n'; }
    void find(const string& v) const { bool found=false; Node* p=head; for(int i=1;i<=n;++i,p=p->next) if(p->value==v) { cout << i << ' '; found=true; } if(!found) cout << "Not found"; cout << '\n'; }
    int remove(const string& v, bool all) {
        if(tail) tail->next=nullptr;
        Node *p=head,*before=nullptr; int count=0;
        while(p) { Node* next=p->next; if(p->value==v) { if(before) before->next=next; else head=next; if(next && doubly()) next->prev=before; if(p==tail) tail=before; delete p; --n; ++count; if(!all) break; } else before=p; p=next; }
        links(); return count;
    }
    void save(const string& path) const { ofstream f(path); if(!f) throw runtime_error("Cannot open file"); const char* marks[]={">","<>",">0","<>0"}; f << marks[type-1] << '\n'; Node* p=head; for(int i=0;i<n;++i,p=p->next) f << p->value << '\n'; if(!f) throw runtime_error("Write error"); }
    void load(const string& path) { if(!empty()) throw runtime_error("List already exists"); ifstream f(path); string s; if(!getline(f,s)) throw runtime_error("Cannot read file"); const char* marks[]={">","<>",">0","<>0"}; int t=0; for(int i=0;i<4;++i) if(s==marks[i]) t=i+1; if(!t) throw runtime_error("Invalid list type"); vector<string> values; while(getline(f,s)) { if(s.empty()) throw runtime_error("Empty element in file"); values.push_back(s); } if(!f.eof()) throw runtime_error("Read error"); type=t; for(const auto& v:values) add(v); }
};
// Проверка целочисленного параметра
int number(const string& s) { size_t pos=0; int v=stoi(s,&pos); if(pos!=s.size()) throw runtime_error("Invalid integer"); return v; }
vector<string> split(const string& s) { vector<string> a; if(s.empty()) return a; size_t start=0; while(true) { size_t end=s.find(',',start); string v=s.substr(start,end==string::npos?end:end-start); if(v.empty()) throw runtime_error("Empty element"); a.push_back(v); if(end==string::npos) break; start=end+1; } return a; }
int main(int argc,char* argv[]) {
    List list;
    try {
        // Параметры командной строки могут идти в любом порядке.
        if(argc!=7) throw runtime_error("Usage: program -t 1 -c 3 -e a,b,c");
        bool t=false,c=false,e=false; int count=0; vector<string> values;
        for(int i=1;i<argc;i+=2) { string key=argv[i], val=argv[i+1]; if(key=="-t"&&!t) { list.type=number(val); t=true; } else if(key=="-c"&&!c) { count=number(val); c=true; } else if(key=="-e"&&!e) { values=split(val); e=true; } else throw runtime_error("Unknown or repeated parameter"); }
        if(!t||!c||!e||list.type<1||list.type>4||count<0||values.size()!=static_cast<size_t>(count)) throw runtime_error("Invalid type or element count");
        for(const auto& v:values) list.add(v);
    } catch(const exception& ex) { cerr << "Error: " << ex.what() << '\n'; return 1; }
    // Меню повторяется до выбора 0.
    string choice,v;
    while(true) {
        cout << "\n1. Add\n2. Print\n3. Find\n4. Remove first\n5. Remove all\n6. Clear list\n7. Save to file\n8. Load from file\n0. Exit\nChoice: ";
        if(!getline(cin,choice)||choice=="0") break;
        try {
            if(choice=="2") list.print();
            else if(choice=="6") { list.clear(); cout << "List cleared\n"; }
            else if(choice=="1"||choice=="3"||choice=="4"||choice=="5"||choice=="7"||choice=="8") {
                cout << ((choice=="7"||choice=="8")?"File name: ":"Element: "); if(!getline(cin,v)) break; if(v.empty()) throw runtime_error("Empty input");
                if(choice=="1") list.add(v); else if(choice=="3") list.find(v); else if(choice=="4"||choice=="5") cout << "Removed: " << list.remove(v,choice=="5") << '\n'; else if(choice=="7") { list.save(v); cout << "Saved\n"; } else { list.load(v); cout << "Loaded\n"; }
            } else cout << "Invalid choice\n";
        } catch(const exception& ex) { cout << "Error: " << ex.what() << '\n'; }
    }
    return 0;
}
