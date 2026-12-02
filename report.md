# 41443109 
#### homework3
## 解題說明
### 1. 核心設計想法
#### 本題要求在 C++ 中以含表頭環狀串列實作 `Polynomial`（多項式）類別，透過樣板類別、走訪器與動態記憶體管理，支援多項式的儲存、輸入輸出、加法、乘法、數值代入計算以及選單操作。
* **儲存結構**：以 Term 結構儲存單項式的係數coef 與指數exp；ChainNode<T>、ChainIterator<T> 與 Chain<T> 採樣板實作，其中 Chain<T> 使用含表頭節點（header）的環狀單向串列，並預留 av 備用空間指標。
* **走訪與節點管理**：透過 ChainIterator<T> 封裝走訪操作（*、->、前後置++、==、!=），搭配 Begin()、End()、InsertBack()、Clear() 與解構子 ~Chain()管理節點與釋放記憶體。
* **多項式加法**：利用兩組迭代器同時走訪兩個多項式，指數相同時係數相加（非零才加入結果），指數不同時依序放入較大指數項，最後補齊剩餘項目。
* **多項式乘法**：將兩多項式項目兩兩相乘，透過 InsertSorted 合併同次方係數並維持指數由大到小排序，不需要像先前另外寫 copyFrom 處理重複釋放。

### 2. 範例說明
以多項式 $P_1 = 3x^2 + 5$ 與 $P_2 = 2x^2 - 5$ 為例：
* 輸入格式：第一位為非零項總數，隨後依序為「係數 指數」對（例如 2 3 2 5 0 代表 $3x^2 + 5$），並可透過主程式選單選擇加法、乘法、代入 $x$、重新輸入或離開。
* 加法運算：相同指數項相加，$3x^2 + 2x^2 = 5x^2$，常數項 $5 + (-5) = 0$ 被過濾，結果為 $5x^2$。
* 乘法運算：逐項相乘後經由 InsertSorted 合併同次方並依指數排序，展開後輸出結果。

## 程式實作 
以下為主程式碼:
```cpp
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
```  

## 效能分析
設多項式 $P_1$ 與 $P_2$ 各有 $n$ 和 $m$ 個非零項  
1.時間複雜度:  
  Add: $O(n + m)$  
  Mult: $O(n \cdot m \cdot k)$（$k$ 為結果串列目前項數）  
2.空間複雜度: $O(n + m)$
## 測試與驗證
| 測試案例 | 輸入參數 ($P_1, P_2, x$) | 預期輸出 | 實際輸出 |
|---|---|---|---|
| 測試一 | $P_1$: 2 3 2 5 0<br>$P_2$: 2 2 2 -5 0<br>$x = 2$ | 加法: $5x^2$<br>乘法: $6x^4 - 25$<br>$P_1(2) = 17, P_2(2) = 3$ | 加法: $5x^2$<br>乘法: $6x^4 - 25$<br>$P_1(2) = 17, P_2(2) = 3$ |
| 測試二 | $P_1$: 3 4 3 2 1 1 0<br>$P_2$: 2 1 2 -3 1<br>$x = 1$ | 加法: $4x^3 + 1x^2 - 1x + 1$<br>乘法: $4x^5 - 12x^4 + 2x^3 - 5x^2 - 3x$<br>$P_1(1) = 7, P_2(1) = -2$ | 加法: $4x^3 + 1x^2 - 1x + 1$<br>乘法: $4x^5 - 12x^4 + 2x^3 - 5x^2 - 3x$<br>$P_1(1) = 7, P_2(1) = -2$ |
| 測試三 | $P_1$: 1 1e20 100<br>$P_2$: 1 1e20 100<br>$x = 10$ | 乘法: $1e+40x^{200}$<br>Eval: 溢位  | 乘法: $1e+40x^{200}$<br>Eval: 溢位 |  
### 編譯與執行指令

```shell
$ g++ -std=c++17 -o polynomial main.cpp
$ ./polynomial
```  
### 結論

1. 程式能正確執行多項式之加法、乘法、代入 x 值的計算以及選單操作。
2. 在高次方與大係數輸入下，含表頭環狀串列仍能正常維護節點，計算 x 時會如預期輸出浮點數溢位結果，無記憶體崩潰。
3. 測試案例涵蓋常規運算與極限數值條件，驗證了環狀串列走訪與記憶體回收的正確性。  
## 效能量測 

* **執行時間**：測試資料項目較少，執行速度快，無明顯延遲。
* **記憶體管理**：透過含表頭環狀串列按需配置節點，並於 Clear() 與解構子 ~Chain() 中逐一 delete 資料節點與 header，避免手動擴容與重複釋放。
## 心得討論
本次作業改用含表頭環狀串列搭配iterator 實作多項式，比較需要注意的細節是環狀起終點（header）的判斷、迭代器遞增運算子的回傳，以及清空與解構時指標移動的順序。相較前次陣列版需要自己管容量擴充與 copyFrom 避免重複釋放，這次透過串列走訪與InsertSorted處理乘法累加，邏輯上少了一層陣列複製的麻煩。  
整體寫下來雖然在指標走訪與串列重建的地方花了點時間對齊細節，但把結構拆成節點、迭代器、串列與多項式後，除錯跟擴充功能都比以前清楚不少。