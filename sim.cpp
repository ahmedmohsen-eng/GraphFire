#include <bits/stdc++.h>
using namespace std;

bool multicases_=true;

#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>
using namespace __gnu_pbds;
// template<class  T>using ordered_multiset = tree<T,null_type,less_equal<T>,rb_tree_tag,tree_order_statistics_node_update>;
template<typename T>using ordered_multiset = tree<pair<T, int>, null_type, less<pair<T, int>>, rb_tree_tag, tree_order_statistics_node_update>;
template<typename T>using ordered_set = tree<T,null_type,less<T>,rb_tree_tag,tree_order_statistics_node_update>;

using ll = long long;
#define int long long//<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<??
typedef unsigned long long u64;//this or the one  below
#define ull unsigned long long

void setIO(string s) {
	freopen((s + ".in").c_str(), "r", stdin);
	freopen((s + ".out").c_str(), "w", stdout);
}

int get_first_bit(long long n){
	if(n == 0) return -1;///////
	return 63 - __builtin_clzll(n);
}

int get_bit_count(long long n){
	return __builtin_popcountll(n);
}

void pre_compute(){
	
}


//////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////



// Cell values: 0 = street, 1 = wood building, 2 = concrete building, 3 = empty


struct node{
	int type;    // 0 = street, 1 = wood, 2 = concrete, 3 = empty
    int burned;  // 0 = unburned, 1 = burning, 2 = burned out
    int timer;   // remaining burning steps
};


vector<vector<node>>grid;
//gen


struct SimResult {
    double burned_fraction;
    double max_radius;
};

SimResult simulate_radius(vector<vector<node>>grid,int root_x, int root_y, double wind_speed, double wind_angle, uint64_t seed){//0-indexed
	
	int n=grid.size();
	int m=grid[0].size();
	
	mt19937_64 rng(seed);
	uniform_real_distribution<double> dist(0.0, 1.0);//////////////////////////////////////////??
	
	
	
	
	
	double w_cos = cos(wind_angle);
    double w_sin = sin(wind_angle);
    double base_p = 0.35;
    int burn_duration = 3;
	
	//we put this here to check the validation (to count the total burnable buildings)
	int total_buildings = 0;
    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++)
            if (grid[i][j].type == 1 || grid[i][j].type == 2)
                total_buildings++;
	
	if (total_buildings == 0 || (grid[root_x][root_y].type != 1 && grid[root_x][root_y].type != 2))
        return {0.0, 0.0};
	
	
	
	
	int dx[]={0,1,0,-1,1,1,-1,-1};
	int dy[]={1,0,-1,0,1,-1,1,-1};
	
	
	auto valid=[&](double x,int y){
		if(0<=x&&x<n&&0<=y&&y<m)
			return true;
		return false;
	};
	
	
	
	//////rule of propagation
	// p = 
	//base_p * material_factor * 
				//(1 + wind_speed * cos(direction_to_neighbour - wind_angle))
	
	//we used some randomness
	
	auto propagated=[&](int dir_idx,const node& target){//////
		
		double mat_factor = (target.type == 1) ? 1.0 : 0.3;
		double len = hypot((double)dx[dir_idx], (double)dy[dir_idx]);
		double align = (dx[dir_idx] * w_cos + dy[dir_idx] * w_sin) / len;
		double p = base_p * mat_factor * (1.0 + wind_speed * align);
		p = clamp(p, 0.0, 1.0);
		return dist(rng) < p;	
		
	};
	
	
	//bfs
	
	queue<pair<int,int>>q;
	
	grid[root_x][root_y].burned=1;
	grid[root_x][root_y].timer=burn_duration;/////////////
	
	q.push({root_x,root_y});
	
	
	
	int burned_count=1;
	double max_r=0.0;
	
	
	while(!q.empty()){
		
		int sz=q.size();
		
		while(sz--){
			
			auto [x,y] = q.front();
			q.pop();
			
			for(int k=0;k<8;k++){
				int nx=x+dx[k],ny=y+dy[k];
				if(!valid(nx,ny))continue;
				if (grid[nx][ny].burned != 0) continue; 
				if (grid[nx][ny].type != 1 && grid[nx][ny].type != 2) continue; 
				
				if(propagated(k,grid[nx][ny])){
					
					grid[nx][ny].burned=1;
					grid[nx][ny].timer=burn_duration;
					
					q.push({nx,ny});
					
					burned_count++;
					
					max_r=max(max_r,hypot((double)(nx - root_x), (double)(ny - root_y)));
					
				}
				
				
			}
			//end of the for loop
			
			
			
			/////each step has time =1 
			grid[x][y].timer--;
			
			if(grid[x][y].timer>0){
				q.push({x,y});
			} else {
				grid[x][y].burned=2;
			}
			
			
		}
		//end of the inner while loop
		
		
		
		
	}
	//end of the inner while loop
	
	return {(double)burned_count / total_buildings, max_r};
	
}
	
//////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////



//input used to generate:
/*





*/



void solve(int tc){
	// //dbg:
	 // cerr<<"at the test case no."<<tc<<" : \n";
	
	
	
}

signed main(){
	ios::sync_with_stdio(0);cin.tie(0);
	
	//setIO("problemname");
	
	//the following output way overwrites the file:
	
	// freopen("problemname.in", "r", stdin);
	// // the following line creates/overwrites the output file
	// freopen("problemname.out", "w", stdout);
	
	
	
	pre_compute();
	
	//
	cout<<setprecision(10)<<fixed;
	
	int tc=1;
	if(multicases_)cin>>tc;
	for(int _=1;_<=tc;_++){
		solve(_);
	}
	return 0;
}







/*


	queue<pair<int, int>> q;
    grid[root_x][root_y].burned = 1;
    grid[root_x][root_y].timer = burn_duration;
    q.push({root_x, root_y});

    int burned_count = 1;
    double max_r = 0.0;

    while (!q.empty()) {
        int sz = q.size();
        while (sz--) {
            auto [x, y] = q.front();
            q.pop();

            for (int k = 0; k < 8; k++) {
                int nx = x + dx[k];
                int ny = y + dy[k];
                if (nx < 0 || nx >= n || ny < 0 || ny >= m) continue;

                Node& nxt = grid[nx][ny];
                if (nxt.burned != 0) continue;
                if (nxt.type != 1 && nxt.type != 2) continue; // street or empty

                double mat_factor = (nxt.type == 1) ? 1.0 : 0.3;
                double len = hypot((double)dx[k], (double)dy[k]);
                double align = (dx[k] * w_cos + dy[k] * w_sin) / len;
                double p = base_p * mat_factor * (1.0 + wind_speed * align);
                p = clamp(p, 0.0, 1.0);

                if (dist(rng) < p) {
                    nxt.burned = 1;
                    nxt.timer = burn_duration;
                    q.push({nx, ny});
                    burned_count++;
                    max_r = max(max_r, hypot((double)(nx - root_x), (double)(ny - root_y)));
                }
            }

            grid[x][y].timer--;
            if (grid[x][y].timer > 0) {
                q.push({x, y}); // keeps burning next step
            } else {
                grid[x][y].burned = 2; // burned out
            }
        }
    }

    return {(double)burned_count / total_buildings, max_r};






*/
