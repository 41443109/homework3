#include <iostream>
#include <cmath>
using namespace std;

template <class T> class ChainNode;
template <class T> class Chain;
template <class T> class ChainIterator;
//1.節點
template <class T>
class ChainNode{
    friend class Chain<T>;
    friend class ChainIterator<T>;
private:
    T data;
    ChainNode<T>* link;
public:
    ChainNode(const T& element, ChainNode<T>* next = nullptr){
        data=element;
        link=next;
    }
    ChainNode(ChainNode<T>* next = nullptr){
        link=next;
    }
};

//2.迭代器
template <class T>
class ChainIterator{
private:
    ChainNode<T>* current;
public:
    ChainIterator(ChainNode<T>* startNode = nullptr){
        current=startNode;
    }
    T& operator*() const{
        return current->data;
    }
    T* operator->() const{
        return &current->data;
    }
    // 移下一格
    ChainIterator<T>& operator++(){
        current=current->link;
        return *this;
    }
    ChainIterator<T> operator++(int){
        ChainIterator<T> a=*this;
        current=current->link;
        return a;
    }
    bool operator!=(const ChainIterator<T>& right) const{
        return current!=right.current;
    }
    bool operator==(const ChainIterator<T>& right) const{
        return current==right.current;
    }
};
//3.環狀串列
template <class T>
class Chain {
private:
    ChainNode<T>* header;

    static ChainNode<T>* av;
    ChainNode<T>* GetNode(const T& element, ChainNode<T>* next = nullptr);
    void RetNode(ChainNode<T>*& x);
public:
    Chain() {
    header = new ChainNode<T>();
    header->link = header;
    }

    ~Chain() {
        ChainNode<T>* curr=header->link;
        while (curr !=header){
            ChainNode<T>* next=curr->link;
            delete curr;
            curr = next;
        }
        delete header;
        header = nullptr;
        
    }

    ChainIterator<T> Begin() const {
    return ChainIterator<T>(header->link);
}
ChainIterator<T> End() const {
    return ChainIterator<T>(header);
}

void InsertBack(const T& element) {
    ChainNode<T>* curent = header;
    while (curent->link != header) {
        curent = curent->link;
    }
    curent->link = new ChainNode<T>(element, header);
}
// 清空保留表頭
void Clear() {
    ChainNode<T>* curent = header->link;
    while (curent != header) {
        ChainNode<T>* next = curent->link;
        delete curent;
        curent = next;
    }
    header->link = header;
}
};

template <class T>
ChainNode<T>* Chain<T>::av = nullptr;

struct Term {
    float coef;
    int exp;
    Term(float c = 0, int e = 0) {
        coef=c;
        exp=e;
    }
};

class Polynomial {
private:
    Chain<Term> poly;

public:
    void AddTerm(float c, int e) {
        if (c==0) return;
        poly.InsertBack(Term(c,e));
    }

    // 合併同次 排大小
    void InsertSorted(float c, int e) {
        if (c==0) return;
        for (auto it=poly.Begin(); it!=poly.End(); ++it) {
            if (it->exp==e) {
                it->coef+=c;
                return;
            }
        }
        Chain<Term> temp;
        bool placed=false;

        for (auto it=poly.Begin(); it!=poly.End(); ++it) {
            if (!placed && e> it->exp) {
                temp.InsertBack(Term(c,e));
                placed=true;
            }
            temp.InsertBack(Term(it->coef,it->exp));
        }
        if (!placed) {
            temp.InsertBack(Term(c,e));
        }

        poly.Clear();
        for (auto it=temp.Begin(); it!=temp.End(); ++it) {
            poly.InsertBack(Term(it->coef,it->exp));
        }
    }

    Polynomial Add(const Polynomial& b) const {
        Polynomial res;
        auto Aa=poly.Begin();
        auto Bb=b.poly.Begin();
        while (Aa!=poly.End() && Bb!=b.poly.End()) {
            if (Aa->exp==Bb->exp) {
                float sum=Aa->coef+Bb->coef;
                if (sum!=0) res.AddTerm(sum,Aa->exp);
                ++Aa;
                ++Bb;
            } else if (Aa->exp > Bb->exp) {
                res.AddTerm(Aa->coef,Aa->exp);
                ++Aa;
            } else {
                res.AddTerm(Bb->coef,Bb->exp);
                ++Bb;
            }
        }
        while (Aa!=poly.End()) {
            res.AddTerm(Aa->coef,Aa->exp);
            ++Aa;
        }
        while (Bb!=b.poly.End()) {
            res.AddTerm(Bb->coef,Bb->exp);
            ++Bb;
        }
        return res;
    }
    // 相乘(用相加排大小)
    Polynomial Mult(const Polynomial& b) const {
        Polynomial res;
        for (auto Aa=poly.Begin(); Aa!=poly.End(); ++Aa) {
            for (auto Bb=b.poly.Begin(); Bb!=b.poly.End(); ++Bb) {
                res.InsertSorted(Aa->coef*Bb->coef,Aa->exp+Bb->exp);
            }
        }
        return res;
    }
    float Eval(float x) const {
        float total=0;
        for (auto it=poly.Begin(); it!=poly.End(); ++it) {
            total+=it->coef*pow(x,it->exp);
        }
        return total;
    }
    friend istream& operator>>(istream& is, Polynomial& p) {
        p.poly.Clear();
        int n,e;
        float c;
        is>>n;
        for (int i=0; i<n; i++) {
            is>>c>>e;
            p.AddTerm(c,e);
        }
        return is;
    }
    friend ostream& operator<<(ostream& os, const Polynomial& p) {
        if (p.poly.Begin()==p.poly.End()) {
            os<<"0";
            return os;
        }
        bool first=true;
        for (auto it=p.poly.Begin(); it!=p.poly.End(); ++it) {
            float c=it->coef;
            int e=it->exp;
            if (!first && c>0) os<<" + ";
            else if (c<0) {
                os<<" - ";
                c=-c;
            }
            os<<c<<"x^"<<e;
            first=false;
        }
        return os;
    }
};

int main() {
    Polynomial p1,p2;

    cout<<"格式 第一位為項數 係數 指數 係數 指數\n"
        <<"ex: 2x^3+5x^1請輸入 2 2 3 5 1\n";
    cout<<"請輸入第一個多項式:";
    cin>>p1;
    cout<<"多項式為:"<<p1<<"\n";
    cout<<"請輸入第二個多項式:";
    cin>>p2;
    cout<<"多項式2為"<<p2<<"\n";
    int choice=-1;
    // 選單
    while (choice!=0) {
        cout<<"=== 請選擇功能 ===\n";
        cout<<"1.多項式相加"<<endl;
        cout<<"2.多項式相乘"<<endl;
        cout<<"3.代入x"<<endl;
        cout<<"4.重新輸入多項式"<<endl;
        cout<<"0.離開"<<endl;
        cout<<"請輸入選項:";
        cin>>choice;
        switch (choice) {
            case 1:
                cout<<"多項式加法:p1+p22="<<p1.Add(p2)<<"\n";
                break;
            case 2:
                cout<<"多項式乘法:p1*p2="<<p1.Mult(p2)<<"\n";
                break;
            case 3: {
                float x;
                cout<<"請輸入x值:";
                cin>>x;
                cout<<"x="<<x<<":\n";
                cout<<"p1("<<x<<")="<<p1.Eval(x)<<"\n";
                cout<<"p2("<<x<<")="<<p2.Eval(x)<<"\n";
                break;
            }
            case 4:
                cout<<"請輸入第一個多項式:";
                cin>>p1;
                cout<<"多項式為:"<<p1<<"\n";
                cout<<"請輸入第二個多項式:";
                cin>>p2;
                cout<<"多項式2為"<<p2<<"\n";
                break;
            case 0:
                cout<<"結束程式\n";
                break;
            default:
                cout<<"請重新輸入\n";
                break;
        }
    }
    return 0;
}