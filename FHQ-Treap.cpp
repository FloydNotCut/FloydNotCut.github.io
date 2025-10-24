#include<bits/stdc++.h>
#define cin std::cin
#define cout std::cout
#define endl std::endl
#define ios std::ios

// 自定义pair结构体，用于split操作返回两个子树
struct pair
{
	int a,b;  // a:左子树根节点，b:右子树根节点
	pair(int a_=0,int b_=0) { a=a_; b=b_; }
};

const int N = 6e6 + 10;  // 节点池大小

// 数组存储Treap节点信息
int key[N];      // 节点的键值
int wei[N];      // 节点的随机权重（优先级）
int size[N];     // 以该节点为根的子树大小
int son[N][2];   // 左右儿子节点，son[u][0]左儿子，son[u][1]右儿子

int n, m, cnt, ans, seed = 1, root, last;

// 更新节点u的子树大小
inline void pushup(int u) { 
    size[u] = size[son[u][0]] + size[son[u][1]] + 1; 
}

/**
 * 按键值k分割Treap
 * @param u 当前子树根节点
 * @param k 分割键值
 * @return 返回pair，a为键值<=k的子树，b为键值>k的子树
 */
pair split(int u, int k)
{
	if(!u) return pair(0,0);  // 空树直接返回
    
	if(key[u] < k)  // 当前节点键值小于k，分割右子树
    {
		pair t = split(son[u][1], k);  // 递归分割右子树
		son[u][1] = t.a;       // 将分割后的左部分作为当前节点的右子树
		pushup(u);             // 更新当前节点大小
		return pair(u, t.b);   // 返回当前节点和分割后的右部分
	}
    else  // 当前节点键值>=k，分割左子树
    {
		pair t = split(son[u][0], k);  // 递归分割左子树
		son[u][0] = t.b;       // 将分割后的右部分作为当前节点的左子树
		pushup(u);             // 更新当前节点大小
		return pair(t.a, u);    // 返回分割后的左部分和当前节点
	}
}

/**
 * 合并两个Treap
 * @param u 左子树根节点（所有键值<=右子树）
 * @param v 右子树根节点（所有键值>左子树）
 * @return 合并后的根节点
 */
int merge(int u, int v)
{
	if(!u||!v) return u+v;  // 有一个为空则返回另一个
    
	if(wei[u]<wei[v])  // u的优先级更高，将v合并到u的右子树
    {
		son[u][1] = merge(son[u][1],v);  // 递归合并
		pushup(u);     // 更新u的大小
		return u;       // u作为合并后的根节点
	}
    else  // v的优先级更高，将u合并到v的左子树
    {
		son[v][0] = merge(u,son[v][0]);  // 递归合并
		pushup(v);     // 更新v的大小
		return v;       // v作为合并后的根节点
	}
}

/**
 * 插入键值k
 * @param k 要插入的键值
 */
void insert(int k)
{
	key[++cnt] = k;        // 分配新节点，存储键值
    wei[cnt] = rand();     // 生成随机优先级
    size[cnt] = 1;         // 初始化子树大小为1
    
    // 按k分割原树，将新节点插入到合适位置
	pair t = split(root,k);
	root = merge(merge(t.a,cnt),t.b);  // 合并三部分
}

/**
 * 删除键值k
 * @param k 要删除的键值
 */
void eraser(int k)
{
	pair x,y;
    // 第一次分割：x.a包含所有<k的节点，x.b包含所有>=k的节点
	x = split(root,k);
    // 第二次分割：y.a包含所有==k的节点，y.b包含所有>k的节点
	y = split(x.b,k+1);
    // 合并y.a的左右子树（删除根节点）
	y.a = merge(son[y.a][0],son[y.a][1]);
    // 重新合并所有部分
	root = merge(x.a,merge(y.a,y.b));
}

/**
 * 查找键值k的排名（第几小）
 * @param k 要查找的键值
 * @return k的排名（1-based）
 */
int find1(int k)
{
	int re;
    // 分割树，左子树大小+1就是k的排名
	pair t = split(root,k);
	re = size[t.a] + 1;    // 计算排名
	root = merge(t.a,t.b); // 恢复原树
	return re;
}

/**
 * 查找排名为k的键值
 * @param k 排名（1-based）
 * @return 排名为k的键值
 */
int find2(int k)
{
	int pos = root;
	while(pos)
    {
        // 找到目标节点
		if(k==size[son[pos][0]]+1)
            return key[pos];
        // 在左子树中继续查找
		if(k<=size[son[pos][0]])
            pos=son[pos][0];
        // 在右子树中继续查找
		else
        {
            k -= size[son[pos][0]]+1;  // 减去左子树和当前节点的大小
            pos=son[pos][1];
        }
	}
}

/**
 * 查找键值k的前驱（小于k的最大值）
 * @param k 键值
 * @return 前驱节点键值
 */
int lst(int k) { 
    return find2(find1(k)-1); 
}

/**
 * 查找键值k的后继（大于k的最小值）
 * @param k 键值
 * @return 后继节点键值
 */
int nxt(int k) { 
    return find2(find1(k+1)); 
}

int main()
{
    // 输入输出优化
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    
    // 读入初始数据
	cin >> n >> m;
	for(int i = 1; i <= n; i++)
    {
        int a;
		cin >> a;
		insert(a);  // 插入初始节点
	}
    
    // 处理m个操作
	for(int i = 1; i <= m; i++)
    {
		int op, x;
        cin >> op >> x;
        
        // 操作1：插入(x ^ last)
		if(op == 1)
            insert(x ^ last);
        // 操作2：删除(x ^ last)  
		if(op == 2)
            eraser(x ^ last);
        // 操作3：查询(x ^ last)的排名
		if(op == 3)
        {
            last = find1(x ^ last);
            ans ^= last;  // 异或统计答案
        }
        // 操作4：查询排名为(x ^ last)的键值
		if(op == 4)
        {
            last = find2(x ^ last);
            ans ^= last;
        }
        // 操作5：查询(x ^ last)的前驱
		if(op == 5)
        {
            last = lst(x ^ last);
            ans ^= last;
        }
        // 操作6：查询(x ^ last)的后继
		if(op == 6)
        {
            last = nxt(x ^ last);
            ans ^= last;
        }
	}
    
    // 输出最终答案
	cout << ans << '\n';
	return 0;
}
