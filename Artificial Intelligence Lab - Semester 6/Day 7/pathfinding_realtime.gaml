/**
 * Real-Time and Innovative Pathfinding Algorithms Comparison
 * Implements: D* Lite (Simulated), LRTA*, Artificial Potential Fields (APF), RRT*, and Bug 2
 */

model RealtimePathfinding

global {
	// Grid dimensions
	int grid_rows <- 50;
	int grid_cols <- 50;
	
	// Grid representation: 1 = path, 0 = wall
	list<list<int>> grid;
	
	// Algorithm parameters
	string algorithm_type <- "LRTA*" among: ["LRTA*", "RTA*", "Bug 2", "RRT*", "LSS-LRTA*"];
	string old_algorithm <- "LRTA*";
	
	// Bug 2 Parameters
	float bug_m_threshold <- 0.8 min: 0.1 max: 2.0;

	// LSS-LRTA* Parameters
	int lss_lookahead <- 20 min: 1 max: 100;
	
	// RRT* Parameters
	int rrt_samples_per_step <- 10 min: 1 max: 100;
	
	// Simulation Density
	float obstacle_probability <- 0.15 min: 0.0 max: 0.5;
	
	// Start and goal positions
	point start_pos;
	point goal_pos;
	point current_agent_pos;
	
	// Search statistics
	int steps_taken <- 0;
	float total_distance <- 0.0;
	bool goal_reached <- false;
	bool search_active <- false;
	
	// Algorithm specific data
	map<string, float> h_values; // For LRTA*
	list<point> rrt_tree; // For RRT*
	map<point, point> rrt_parents; // To reconstruct the path
	point bug_dir; // For Bug 2 (current heading)
	bool bug_following_wall <- false;
	point bug_hit_point; // Where we started following wall
	
	reflex reset_on_change when: algorithm_type != old_algorithm {
		old_algorithm <- algorithm_type;
		do init_simulation;
	}
	
	init {
		do create_grid;
		start_pos <- {2.0, 2.0};
		goal_pos <- {47.0, 47.0};
		current_agent_pos <- start_pos;
		
		loop c over: cell {
			int row <- c.grid_y;
			int col <- c.grid_x;
			c.is_wall <- (grid[row][col] = 0);
			c.is_start <- (col = 2 and row = 2);
			c.is_goal <- (col = 47 and row = 47);
		}
		
		do init_simulation;
	}
	
	action create_grid {
		grid <- 50 list_with (50 list_with (flip(obstacle_probability) ? 0 : 1)); 
		grid[2][2] <- 1;
		grid[47][47] <- 1;
	}
	
	action init_simulation {
		current_agent_pos <- start_pos;
		steps_taken <- 0;
		total_distance <- 0.0;
		goal_reached <- false;
		search_active <- true;
		
		// Reset visualization
		ask cell {
			is_explored <- false;
			is_in_path <- false;
			highlight <- false;
			is_in_rrt <- false;
		}
		
		// Algorithm specific resets
		h_values <- [];
		rrt_tree <- [start_pos];
		rrt_parents <- [];
		cell[int(start_pos.x), int(start_pos.y)].is_in_rrt <- true;
		
		bug_following_wall <- false;
		bug_dir <- {1, 0}; // Initial direction placeholder
	}
	
	reflex step when: search_active and !goal_reached {
		point next_move <- nil;
		
		switch algorithm_type {
			match "LRTA*" { next_move <- lrta_step(); }
			match "RTA*" { next_move <- rta_step(); }
			match "Bug 2" { next_move <- bug2_step(); }
			match "RRT*" { next_move <- rrt_star_step(); }
			match "LSS-LRTA*" { next_move <- lss_lrta_step(); }
		}
		
		if (next_move != nil) {
			total_distance <- total_distance + (current_agent_pos distance_to next_move);
			current_agent_pos <- next_move;
			steps_taken <- steps_taken + 1;
			
			cell c <- cell[int(current_agent_pos.x), int(current_agent_pos.y)];
			c.is_in_path <- true;
			c.is_explored <- true;
			
			if (int(current_agent_pos.x) = int(goal_pos.x) and int(current_agent_pos.y) = int(goal_pos.y)) {
				goal_reached <- true;
				search_active <- false;
				write "Goal reached in " + steps_taken + " steps!";
				do pause;
			}
		} else {
			// write "Waiting or stuck..."; 
		}
	}
	
	// --- LRTA* Implementation ---
	point lrta_step {
		int cx <- int(current_agent_pos.x);
		int cy <- int(current_agent_pos.y);
		string c_key <- string(cx) + "," + string(cy);
		
		list<point> neighbors <- get_walkable_neighbors(current_agent_pos);
		if (empty(neighbors)) { return nil; }
		
		float min_val <- 1e9;
		point best_neighbor <- nil;
		
		loop nb over: neighbors {
			string nb_key <- string(int(nb.x)) + "," + string(int(nb.y));
			float h_nb <- h_values[nb_key] != nil ? h_values[nb_key] : (nb distance_to goal_pos);
			float f_val <- 1.0 + h_nb;
			
			if (f_val < min_val) {
				min_val <- f_val;
				best_neighbor <- nb;
			}
		}
		
		h_values[c_key] <- min_val;
		return best_neighbor;
	}
	
	// --- RTA* Implementation ---
	point rta_step {
		int cx <- int(current_agent_pos.x);
		int cy <- int(current_agent_pos.y);
		string c_key <- string(cx) + "," + string(cy);
		
		list<point> neighbors <- get_walkable_neighbors(current_agent_pos);
		if (empty(neighbors)) { return nil; }
		
		// RTA* is similar to LRTA* but update is different
		// It updates H(s) to the second best f-value (f = cost + H(s'))
		// This makes it explore more aggressively
		float best_f <- 1e9;
		float second_best_f <- 1e9;
		point best_neighbor <- nil;
		
		loop nb over: neighbors {
			string nb_key <- string(int(nb.x)) + "," + string(int(nb.y));
			float h_nb <- h_values[nb_key] != nil ? h_values[nb_key] : (nb distance_to goal_pos);
			float f_val <- 1.0 + h_nb;
			
			if (f_val < best_f) {
				second_best_f <- best_f;
				best_f <- f_val;
				best_neighbor <- nb;
			} else if (f_val < second_best_f) {
				second_best_f <- f_val;
			}
		}
		
		// If only one neighbor, second_best remains 1e9 or we can use best_f + cost
		if (second_best_f > 1e8) { second_best_f <- best_f + 1.0; }
		
		h_values[c_key] <- second_best_f;
		return best_neighbor;
	}
	
	// --- Bug 2 Algorithm ---
	float get_m_dist (point p) {
		// Distance from point p to line segment start-goal
		return abs((goal_pos.y - start_pos.y) * p.x - (goal_pos.x - start_pos.x) * p.y + goal_pos.x * start_pos.y - goal_pos.y * start_pos.x) / (start_pos distance_to goal_pos);
	}
	
	bool is_valid_pos(point p) {
		return (p.x >= 0 and p.x < grid_cols and p.y >= 0 and p.y < grid_rows);
	}
	
	point get_cardinal_dir(point vec) {
		// Snap vector to closest 4-connected direction
		if (abs(vec.x) > abs(vec.y)) {
			return (vec.x > 0) ? {1, 0} : {-1, 0};
		} else {
			return (vec.y > 0) ? {0, 1} : {0, -1};
		}
	}

	point bug2_step {
		// Goal direction calculation
		point target_vec <- {goal_pos.x - current_agent_pos.x, goal_pos.y - current_agent_pos.y};
		if (norm(target_vec) = 0) { return nil; }
		
		if (!bug_following_wall) {
			// Normal move: Pick neighbor that reduces distance the most
			list<point> neighbors <- get_walkable_neighbors(current_agent_pos);
			point best_nb <- nil;
			float min_d <- current_agent_pos distance_to goal_pos;
			
			loop nb over: neighbors {
				float d <- nb distance_to goal_pos;
				if (d < min_d) {
					min_d <- d;
					best_nb <- nb;
				}
			}
			
			if (best_nb != nil) {
				return best_nb;
			} else {
				// Obstacle encountered
				bug_following_wall <- true;
				bug_hit_point <- current_agent_pos;
				// Initial heading for wall following (relative to goal)
				bug_dir <- get_cardinal_dir(target_vec);
				return current_agent_pos; 
			}
		} else {
			// Wall following (M-line logic)
			float d_m <- get_m_dist(current_agent_pos);
			float d_goal <- current_agent_pos distance_to goal_pos;
			float d_hit_goal <- bug_hit_point distance_to goal_pos;
			
			// Leave wall condition: Back on M-line AND closer than when we hit it
			if (d_m < 0.2 and (d_goal < d_hit_goal)) {
				bug_following_wall <- false; 
				return current_agent_pos;
			}
			
			// 1. Try "Left" of current heading
			point left_vec <- {-bug_dir.y, bug_dir.x}; 
			point left_pt <- {current_agent_pos.x + left_vec.x, current_agent_pos.y + left_vec.y};
			
			cell c_left <- is_valid_pos(left_pt) ? cell[int(left_pt.x), int(left_pt.y)] : nil;
			if (c_left != nil and !c_left.is_wall) {
				bug_dir <- left_vec;
				return left_pt; 
			}
			
			// 2. Try "Forward"
			point fwd_pt <- {current_agent_pos.x + bug_dir.x, current_agent_pos.y + bug_dir.y};
			cell c_fwd <- is_valid_pos(fwd_pt) ? cell[int(fwd_pt.x), int(fwd_pt.y)] : nil;
			if (c_fwd != nil and !c_fwd.is_wall) {
				return fwd_pt;
			}
			
			// 3. Rotate Right
			bug_dir <- {bug_dir.y, -bug_dir.x};
			return current_agent_pos; 
		}
	}
	
	// --- RRT* Simplified for Grid ---
	point rrt_star_step {
		// 1. Expand Tree (Active exploration)
		loop i from: 1 to: rrt_samples_per_step {
			point rnd_pt <- {rnd(grid_cols-1), rnd(grid_rows-1)};
			
			// Find nearest node in tree
			point nearest <- rrt_tree at 0;
			float min_d <- 1e9;
			loop node over: rrt_tree {
				float d <- node distance_to rnd_pt;
				if (d < min_d) { min_d <- d; nearest <- node; }
			}
			
			// Extend towards random point by 1 unit
			point dir <- {rnd_pt.x - nearest.x, rnd_pt.y - nearest.y};
			float n <- norm(dir);
			if (n > 0) {
				point new_node <- {round(nearest.x + dir.x/n), round(nearest.y + dir.y/n)};
				
				// Validate
				if (is_valid_pos(new_node)) {
					cell c <- cell[int(new_node.x), int(new_node.y)];
					if (c != nil and !c.is_wall and !c.is_in_rrt) {
						rrt_tree << new_node;
						rrt_parents[new_node] <- nearest;
						c.is_in_rrt <- true;
						c.highlight <- true;
					}
				}
			}
		}
		
		// 2. Check if a path to goal exists in tree
		point goal_node <- nil;
		loop node over: rrt_tree {
			if (int(node.x) = int(goal_pos.x) and int(node.y) = int(goal_pos.y)) {
				goal_node <- node;
				break;
			}
		}
		
		if (goal_node != nil) {
			// Backtrack from goal to find the next step for current_agent_pos
			point tracer <- goal_node;
			point next_step_from_current <- nil;
			
			// We only want the node whose parent is current_agent_pos
			loop while: tracer != nil and rrt_parents[tracer] != nil {
				point p <- rrt_parents[tracer];
				if (int(p.x) = int(current_agent_pos.x) and int(p.y) = int(current_agent_pos.y)) {
					next_step_from_current <- tracer;
					break;
				}
				tracer <- p;
			}
			
			if (next_step_from_current != nil) {
				return next_step_from_current;
			}
		}
		
		// 3. Fallback: If no path to goal yet, hill climb or stay
		list<point> neighbors <- get_walkable_neighbors(current_agent_pos);
		point best_move <- nil;
		float min_goal_dist <- 1e9;
		
		loop nb over: neighbors {
			cell c_nb <- cell[int(nb.x), int(nb.y)];
			if (c_nb.is_in_rrt) {
				float d <- nb distance_to goal_pos;
				if (d < min_goal_dist) { min_goal_dist <- d; best_move <- nb; }
			}
		}
		
		return best_move;
	}
	
	// --- LSS-LRTA* Implementation ---
	point lss_lrta_step {
		// Lookahead Search Space LRTA*
		// 1. Local A* Expansion (limited by lookahead_depth)
		
		map<point, float> g_score <- [current_agent_pos::0.0];
		map<point, point> parents <- [];
		list<point> open <- [current_agent_pos];
		list<point> closed <- [];
		
		// Run A* up to N expansions
		loop while: !empty(open) and length(closed) < lss_lookahead {
			// Get best f-score node from Open
			point current <- nil;
			float min_f <- 1e9;
			
			loop n over: open {
				string n_key <- string(int(n.x)) + "," + string(int(n.y));
				float h <- h_values[n_key] != nil ? h_values[n_key] : (n distance_to goal_pos);
				float f <- g_score[n] + h;
				if (f < min_f) { min_f <- f; current <- n; }
			}
			
			if (current = nil) { break; } // Should not happen
			
			remove current from: open;
			closed << current;
			
			// Goal check
			if (int(current.x) = int(goal_pos.x) and int(current.y) = int(goal_pos.y)) {
				// We found the goal! Just move towards it.
				point tracer <- current;
				loop while: parents[tracer] != nil and parents[tracer] != current_agent_pos {
					tracer <- parents[tracer];
				}
				return tracer;
			}
			
			// Expansion
			list<point> nbs <- get_walkable_neighbors(current);
			loop nb over: nbs {
				if (!(nb in closed) and !(nb in open)) {
					g_score[nb] <- g_score[current] + (current distance_to nb);
					parents[nb] <- current;
					open << nb;
				}
			}
		}
		
		// 2. Learning Phase
		// Identify the best node on the Fringe (Open List)
		if (empty(open)) { return nil; } // Stuck
		
		float min_orbit_f <- 1e9;
		
		loop n over: open {
			string n_key <- string(int(n.x)) + "," + string(int(n.y));
			float h <- h_values[n_key] != nil ? h_values[n_key] : (n distance_to goal_pos);
			float f <- g_score[n] + h; 
			if (f < min_orbit_f) { min_orbit_f <- f; }
		}
		
		// Update heuristics of all expanded nodes (Closed List)
		// h(s) = max(h(s), min_f_on_fringe - g(s))
		loop n over: closed {
			string n_key <- string(int(n.x)) + "," + string(int(n.y));
			float new_h <- min_orbit_f - (g_score[n]);
			// Ensure H is monotonic (non-decreasing)
			if (h_values[n_key] = nil or new_h > h_values[n_key]) {
				h_values[n_key] <- new_h;
			}
		}
		
		// 3. Movement Phase
		// Move towards the best node on the open list
		point target <- nil;
		float best_f <- 1e9;
		loop n over: open {
			string n_key <- string(int(n.x)) + "," + string(int(n.y));
			float h <- h_values[n_key] != nil ? h_values[n_key] : (n distance_to goal_pos); // Used updated H? No, usually use old H for target selection, but updated H for consistency.
			float f <- g_score[n] + h;
			if (f < best_f) { best_f <- f; target <- n; }
		}
		
		if (target != nil) {
			point tracer <- target;
			loop while: parents[tracer] != nil and parents[tracer] != current_agent_pos {
				tracer <- parents[tracer];
			}
			return tracer;
		}
		
		return current_agent_pos;
	}

	list<point> get_walkable_neighbors(point p) {
		list<point> res <- [];
		loop dir over: [{0,-1}, {0,1}, {-1,0}, {1,0}] {
			int nx <- int(p.x + dir.x);
			int ny <- int(p.y + dir.y);
			if (nx >= 0 and nx < grid_cols and ny >= 0 and ny < grid_rows) {
				if (grid[ny][nx] != 0) { res << {nx, ny}; }
			}
		}
		return res;
	}
}

grid cell height: grid_rows width: grid_cols neighbors: 4 {
	bool is_wall <- false;
	bool is_start <- false;
	bool is_goal <- false;
	bool is_explored <- false;
	bool is_in_path <- false;
	bool highlight <- false;
	bool is_in_rrt <- false;
	
	aspect default {
		if (is_wall) {
			draw square(1.0) color: #black;
		} else if (is_start) {
			draw circle(0.5) color: #green;
		} else if (is_goal) {
			draw circle(0.5) color: #red;
		} else if (is_in_path) {
			draw square(0.8) color: #blue;
		} else if (is_in_rrt and world.algorithm_type = "RRT*") {
			draw square(0.3) color: #purple; 
		} else if (highlight) {
			draw square(1.0) color: #yellow;
		} else if (is_explored) {
			draw square(1.0) color: #lightgrey;
		} else {
			draw shape color: #white border: #black;
		}
		
		if (self.grid_x = int(world.current_agent_pos.x) and self.grid_y = int(world.current_agent_pos.y)) {
			draw circle(0.6) color: #orange;
		}
	}
}

experiment realtime_comparison type: gui {
	parameter "Algorithm" var: algorithm_type category: "General";
	parameter "Obstacle Density" var: obstacle_probability category: "General";
	
	parameter "Bug 2: M-Line Threshold" var: bug_m_threshold category: "Bug 2";
	
	parameter "LSS-LRTA*: Lookahead Depth" var: lss_lookahead category: "LSS-LRTA*";
	
	parameter "RRT*: Samples per Tick" var: rrt_samples_per_step category: "RRT*";
	
	output {
		display main_display {
			species cell aspect: default;
		}
		
		monitor "Current Step" value: world.steps_taken;
		monitor "Distance Traveled" value: world.total_distance;
		monitor "Goal Reached" value: world.goal_reached;
	}
}
