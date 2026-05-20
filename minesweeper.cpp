#include <iostream>//输入输出库
#include <vector>//向量库
#include <cstdlib>//时间函数库
#include <ctime>//时间库
using namespace std;//命名空间


void init_board();
void place_mines();
void clear_screen();
void print_board();
bool inbounds(int x,int y);
void revealALL();
void DFS(int x,int y);
bool is_win();
int count_mines(int x,int y);

//rows行，cols列，mines雷数
int rows,cols,mines;

vector<vector<int>> board;
vector<vector<bool>> minesBoard;
vector<vector<bool>> visited;
    
int dx[8]={-1,-1,-1,0,0,1,1,1};
int dy[8]={-1,0,1,-1,1,-1,0,1};


//初始化棋盘
void init_board(){
    board = vector<vector<int>>(rows,vector<int>(cols,-1));//初始化棋盘
    minesBoard = vector<vector<bool>>(rows,vector<bool>(cols,false));//初始化随机雷区
    visited = vector<vector<bool>>(rows,vector<bool>(cols,false));//初始化已排查
}
//随机布雷
void place_mines(){
    int count = 0;
    while (count<mines)
    {
        int x = rand()%rows;
        int y = rand()%cols;
        if (!minesBoard[x][y]){
            minesBoard[x][y]=true;
            count++;
        }
    }
}
//DFS展开
void DFS(int x,int y){
    if(!inbounds(x,y) || visited[x][y] || minesBoard[x][y]){
        return;
    }
    visited[x][y] = true;
    int count = count_mines(x,y);
   board[x][y] = count;
    if(count==0){
        for (int i = 0; i < 8; i++)
        {
            int nx = x+dx[i];
            int ny = y+dy[i];
            if(inbounds(nx,ny) && !visited[nx][ny]){
                DFS(nx,ny);
            }
        }
    }
}

//统计周围雷数
int count_mines(int x,int y){
    int count = 0;
    for (int i = 0; i < 8; i++)
    {
        int nx = x+dx[i];
        int ny = y+dy[i];
        if (inbounds(nx,ny) && minesBoard[nx][ny])
        {
            count++;
        }
    }
    return count;
}
//判断是否胜利
bool is_win(){
    for (int i = 0; i < rows; i++){
        for (int j = 0; j < cols; j++){
            if (!visited[i][j] && !minesBoard[i][j]){
                return false;
            }
        }
    }
    return true;
}
//显示所有雷
void revealALL(){ 
    for(int i = 0; i < rows; i++){
        for(int j = 0; j < cols; j++){  
            visited[i][j] = true;
        }
    }
}
//打印棋盘
void print_board(){
   cout << "  ";//输出列数
    for (int i = 0; i < cols; i++){
        printf("%2d",i+1);
    }
    cout << endl;//换行

    for (int i = 0; i < rows; i++){
        printf("%2d",i+1);//输出行数
        for (int j = 0; j < cols; j++){
            if(!visited[i][j]){
                printf("%2c",'#');
            }else if(minesBoard[i][j]){
                printf("%2c",'*');
            }else if(board[i][j]==0){
                printf("%2c",' ');
            }else if(board[i][j]>0){
                printf("%2d",board[i][j]);
            }else{
                printf("%2c",' ');
            }
        }
        cout << endl;//换行
    }
}
//判断边界
bool inbounds(int x,int y){
    return x>=0 && x<rows && y>=0 && y<cols;
}

//清屏
void clear_screen(){
    system("cls");
}

int main(){
    cout << "程序启动成功" << endl;

    srand(time(0));//随机数种子
    cout << "请输入行数：" << endl;
    cin >> rows;
    cout << "请输入列数：" << endl;
    cin >> cols;
    cout << "请输入雷数：" << endl;
    cin >> mines;

    if(mines <= 0 || mines>=rows*cols){
        cout << "雷数必须>0且<行数*列数" << endl;
        return 0;
    }
    init_board();
    place_mines();

    while (true)
    { 
        //clear_screen();
        print_board();

        cout << "请输入坐标(行 列,从1开始):" << endl;
        int x,y;
        cin >> x >> y;
        x--;y--;
        if (!inbounds(x,y)){
            cout << "输入坐标超出范围" << endl;
            continue;
        }
        if(visited[x][y]){
            cout << "该坐标已翻开" << endl;
            continue;
        }
        if(minesBoard[x][y]){
            cout << "踩到雷了" << endl;
            revealALL();
            print_board();
            break;
        }
        DFS(x,y);

        if(is_win()){
            revealALL();
            print_board();
            cout << "恭喜你，赢了！" << endl;
            break;
        }
    }
    return 0;
}
