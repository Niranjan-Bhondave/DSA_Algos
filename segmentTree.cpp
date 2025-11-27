#include<bits/stdc++.h>
using namespace std;
#define ll long long

int arr[100];
int seg[400];
int n;

void build(int l, int r, int ind){
    if(l == r){
        seg[ind] = arr[l];
        return;
    }

    int mid = l + (r-l)/2;
    //build left side 
    build(l,mid,2*ind +1);

    //build right side
    build(mid+1,r,2*ind+2);

    seg[ind] = seg[2*ind +1] + seg[2*ind + 2];
}

int query(int l, int r, int ql, int qr, int ind){
    //no overlap
    if(qr < l || ql > r)return 0;

    //complete overlap
    if(ql<= l && qr >= r)return seg[ind];

    //partial
    int mid = l + (r-l)/2;
    return query(l,mid,ql,qr,2*ind+1) + query(mid+1,r,ql,qr,2*ind+2);
}

void solve(){
    cin>>n;
    memset(arr,-1,sizeof(arr));
    memset(seg,-1,sizeof(seg));

    for(int i=0;i<n;i++)cin>>arr[i];
    build(0,n-1,0);
    cout<<query(0,n-1,1,3,0)<<endl;
}

int main()
{
    ios::sync_with_stdio(0);
    cin.tie(0);
    solve();
    return 0;
}