#include <bits/stdc++.h>
using namespace std;

bool multicases_=false;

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





// Cell values: 0 = street, 1 = wood building, 2 = concrete building, 3 = empty


struct node{
	int type;    // 0 = street, 1 = wood, 2 = concrete, 3 = empty
    int burned;  // 0 = unburned, 1 = burning, 2 = burned out
    int timer;   // remaining burning steps
};

vector<pair<int,int>>buildings;
vector<vector<node>>grid;

void generate(int n, int m, double density, double wood_fraction, int seed){
	
	buildings.clear();
	grid.assign(n,vector<node>(m));
	
	
	
	
	mt19937_64 rng(seed);
	uniform_real_distribution<double> dist(0.0, 1.0);
	
	
	
	for(int i=0;i<n;i++){
		for(int j=0;j<m;j++){
			
			auto& u = grid[i][j];
			u.burned=0;
			u.timer=0;
			
			
			//Dividing the grid into clean 7x7 residential city blocks 
			//separated by 1-cell-wide roads.
			if(i%8==0||j%8==0){
				u.type=0;
			} else if(dist(rng)>=density){
					//density is the probability that a non-street plot contains a building
				u.type=3;//then it is empty (failed to be a building)
			} else {
				u.type = (dist(rng)<wood_fraction) ? 1 : 2 ;//randomly choosing
				buildings.push_back({i,j});
			}
			
			
		}
	}
	
	
}


 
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
				///dir idx here is the index at the arrays dx,dy
		double mat_factor = (target.type == 1) ? 1.0 : 0.3;
			//material factor
		double len = hypot((double)dx[dir_idx], (double)dy[dir_idx]);
			//length
		double align = (dx[dir_idx] * w_cos + dy[dir_idx] * w_sin) / len;
			//aligning (depends on the directions of wind and propagation)
		double p = base_p * mat_factor * (1.0 + wind_speed * align);
			
		p = clamp(p, 0.0, 1.0);//value generated between 0 and 1
		return dist(rng) < p;	///condition of burning
 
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


void solve(int tc) {
	
	//
	std::filesystem::create_directories("layouts");
		
	
	ofstream out("dataset.csv");
	out << "layout_id,scenario_id,n,m,real_density,real_wood_fraction,root_x,root_y,wind_speed,wind_angle,mean_burned_fraction,mean_max_radius\n";

	int n = 40, m = 40;
	int num_layouts = 30;
	int scenarios_per_layout = 20;
	int N = 50; // replaced with the pilot-study choice

	mt19937_64 master_rng(12345);
		//fixed seed to make the dataset reproducible
	uniform_real_distribution<double> dens_dist(0.30, 0.85);
	uniform_real_distribution<double> wood_dist(0.10, 0.90);
	uniform_real_distribution<double> speed_dist(0.0, 1.0);
	uniform_real_distribution<double> angle_dist(0.0, 2.0 * acos(-1.0));

	int scenario_id = 0;

	for (int layout_id = 0; layout_id < num_layouts; layout_id++) {
		double target_density = dens_dist(master_rng);
		double target_wood = wood_dist(master_rng);

		generate(n, m, target_density, target_wood, (uint64_t)layout_id + 1);
		if (buildings.empty()) continue;

		// Compute actual density and wood fraction on the generated grid
		int non_street = 0, wood_cnt = 0;
		for (int i = 0; i < n; i++) {
			for (int j = 0; j < m; j++) {
				if (grid[i][j].type != 0) non_street++;
				if (grid[i][j].type == 1) wood_cnt++;
			}
		}
		double real_density = (double)buildings.size() / non_street;
		double real_wood = (double)wood_cnt / buildings.size();

		// Save the exact 40x40 grid for Python local feature extraction
		ofstream grid_out("layouts/layout_" + to_string(layout_id) + ".txt");
		for (int i = 0; i < n; i++) {
			for (int j = 0; j < m; j++) {
				grid_out << grid[i][j].type << (j + 1 == m ? "" : " ");
			}
			grid_out << "\n";
		}
		grid_out.close();
		
		
		uniform_int_distribution<int> bld_dist(0, (int)buildings.size() - 1);
				//to take a building and avoiding taking something that doesn't burn

		for (int s = 0; s < scenarios_per_layout; s++) {
			auto [root_x, root_y] = buildings[bld_dist(master_rng)];
			double wind_speed = speed_dist(master_rng);
			double wind_angle = angle_dist(master_rng);

			double sum_burned = 0.0, sum_radius = 0.0;
			
			
			for (int r = 0; r < N; r++) {
				//Monte Carlo Averaging  (running alot of seeds to take results with confidence by avoiding noise of a single run)
				uint64_t run_seed = (uint64_t)scenario_id * 100000ULL + r;
				SimResult res = simulate_radius(grid, root_x, root_y, wind_speed, wind_angle, run_seed);
				sum_burned += res.burned_fraction;
				sum_radius += res.max_radius;
					//we add to the sum to take the mean , as we take only the mean to represent the true risk
			}

			out << layout_id << ","
			    << scenario_id << ","
			    << n << "," << m << ","
			    << real_density << "," << real_wood << ","
			    << root_x << "," << root_y << ","
			    << wind_speed << "," << wind_angle << ","
			    << (sum_burned / N) << "," << (sum_radius / N) << "\n";

			scenario_id++;
		}
	}

	out.close();
	cerr << "Generated " << scenario_id << " scenarios in dataset.csv\n";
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
