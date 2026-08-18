/**
 * A* Pathfinding Visualization Model
 * Ported from Java implementation
 * Shows multiple A* variants with grid exploration visualization
 */

model PathfindingVisualization

global {
	// Grid dimensions
	int grid_rows <- 50;
	int grid_cols <- 50;
	
	// Grid representation: 1 = path, 0 = wall
	list<list<int>> grid;
	
	// Algorithm parameters - can be changed to compare variants
	string algorithm_type <- "A* Euclidean";
	string old_algorithm <- "A* Euclidean";
	float weight_g <- 1.0;  // Weight for g-cost (path cost)
	float weight_h <- 1.0;  // Weight for h-cost (heuristic)
	string heuristic_type <- "EUCLIDEAN"; // Options: "EUCLIDEAN", "MANHATTAN"
	
	// Start and goal positions
	point start_pos;
	point goal_pos;
	
	// Search statistics
	int nodes_expanded <- 0;
	float path_cost <- 0.0;
	bool path_found <- false;
	
	// Visualization data
	map<string, int> explored_nodes;
	map<string, bool> frontier_nodes;
	list<point> final_path;
	
	// Internal algorithm state
	list<map> open_list <- [];
	map best_g <- [];
	map came_from <- [];
	bool search_active <- false;
	
	reflex reset_on_change when: algorithm_type != old_algorithm {
		old_algorithm <- algorithm_type;
		do init_pathfinding;
	}
	
	init {
		do create_grid;
		
		start_pos <- {2.0, 2.0};
		goal_pos <- {47.0, 47.0};
		
		// Start and goal positions
		loop c over: cell {
			int row <- c.grid_y;
			int col <- c.grid_x;
			c.is_wall <- (grid[row][col] = 0);
			c.is_start <- (col = 2 and row = 2);
			c.is_goal <- (col = 47 and row = 47);
		}
		
		do init_pathfinding;
	}
	
	action create_grid {
		// Initialize a 50x50 grid with mostly paths (1) and some random walls (0)
		grid <- 50 list_with (50 list_with (flip(0.2) ? 0 : 1));
		
		// Ensure start and goal are always walkable
		grid[2][2] <- 1;
		grid[47][47] <- 1;
	}
	
	action init_pathfinding {
		explored_nodes <- [];
		frontier_nodes <- [];
		final_path <- [];
		open_list <- [];
		best_g <- [];
		came_from <- [];
		
		nodes_expanded <- 0;
		path_cost <- 0.0;
		path_found <- false;
		search_active <- true;
		
		// Reset visualization flags on all cells
		ask cell {
			is_explored <- false;
			is_in_frontier <- false;
			is_in_path <- false;
		}
		
		switch algorithm_type {
			match "Dijkstra" { weight_g <- 1.0; weight_h <- 0.0; heuristic_type <- "EUCLIDEAN"; }
			match "Greedy" { weight_g <- 0.0; weight_h <- 1.0; heuristic_type <- "EUCLIDEAN"; }
			match "A* Euclidean" { weight_g <- 1.0; weight_h <- 1.0; heuristic_type <- "EUCLIDEAN"; }
			match "A* Manhattan" { weight_g <- 1.0; weight_h <- 1.0; heuristic_type <- "MANHATTAN"; }
			match "Weighted A*" { weight_g <- 1.0; weight_h <- 5.0; heuristic_type <- "MANHATTAN"; }
		}
		
		float start_h <- calculate_heuristic(start_pos, goal_pos, heuristic_type);
		float start_f <- weight_g * 0.0 + weight_h * start_h;
		
		open_list << ['pos'::start_pos, 'g'::0.0, 'h'::start_h, 'f'::start_f];
		best_g[string(int(start_pos.x)) + "," + string(int(start_pos.y))] <- 0.0;
		frontier_nodes[string(int(start_pos.x)) + "," + string(int(start_pos.y))] <- true;
	}
	
	reflex search_step when: search_active and open_list != nil and length(open_list) > 0 {
		int best_idx <- 0;
		float best_f <- float(open_list[0]['f']);
		
		int len <- length(open_list);
		if (len > 1) {
			loop i from: 1 to: len - 1 {
				if float(open_list[i]['f']) < best_f {
					best_idx <- i;
					best_f <- float(open_list[i]['f']);
				}
			}
		}
		
		map current_node <- open_list[best_idx];
		remove index: best_idx from: open_list;
		point current_pos <- point(current_node['pos']);
		int cur_x <- int(current_pos.x);
		int cur_y <- int(current_pos.y);
		string cur_key <- string(cur_x) + "," + string(cur_y);
		
		cell current_cell <- cell grid_at {cur_x, cur_y};
		
		// Skip if already explored
		if (current_cell.is_explored) {
			return;
		}
		
		current_cell.is_explored <- true;
		current_cell.is_in_frontier <- false;
		
		nodes_expanded <- nodes_expanded + 1;
		explored_nodes[cur_key] <- nodes_expanded;
		
		if cur_x = int(goal_pos.x) and cur_y = int(goal_pos.y) {
			path_cost <- float(current_node['g']);
			path_found <- true;
			search_active <- false;
			frontier_nodes <- []; // Clear frontier
			do reconstruct_path(current_pos);
			do pause;
			return;
		}
		
		list<point> neighbors <- get_neighbors(current_pos);
		loop neighbor over: neighbors {
			float new_g <- float(current_node['g']) + 1.0;
			int next_x <- int(neighbor.x);
			int next_y <- int(neighbor.y);
			string neighbor_key <- string(next_x) + "," + string(next_y);
			float neighbor_best_g <- best_g[neighbor_key] != nil ? float(best_g[neighbor_key]) : 999999.0;
			
			if new_g < neighbor_best_g {
				best_g[neighbor_key] <- new_g;
				came_from[neighbor_key] <- current_pos;
				float neighbor_h <- calculate_heuristic(neighbor, goal_pos, heuristic_type);
				open_list << ["pos"::neighbor, "g"::new_g, "h"::neighbor_h, "f"::(weight_g * new_g + weight_h * neighbor_h)];
				cell c_next <- cell grid_at {next_x, next_y};
				c_next.is_in_frontier <- true;
			}
		}
	}
	
	reflex check_failure when: search_active and length(open_list) = 0 {
		search_active <- false;
		write "No path found.";
		do pause;
	}
	
	action reconstruct_path(point end_pos) {
		point current <- end_pos;
		loop while: current != nil {
			cell[int(current.x), int(current.y)].is_in_path <- true;
			string cur_key <- string(int(current.x)) + "," + string(int(current.y));
			current <- came_from[cur_key] != nil ? point(came_from[cur_key]) : nil;
			if (current = start_pos) {
				cell[int(current.x), int(current.y)].is_in_path <- true;
				break;
			}
		}
	}
	
	float calculate_heuristic(point a, point b, string type) {
		int dx <- int(b.x) - int(a.x);
		int dy <- int(b.y) - int(a.y);
		
		if (type = "MANHATTAN") {
			return float(abs(dx) + abs(dy));
		} else {
			return sqrt(float(dx * dx + dy * dy));
		}
	}
	
	list<point> get_neighbors(point current) {
		list<point> neighbors <- [];
		int x <- int(current.x);
		int y <- int(current.y);
		
		if (y > 0 and grid[y - 1][x] != 0) {
			neighbors << {x, y - 1};
		}
		if (y < grid_rows - 1 and grid[y + 1][x] != 0) {
			neighbors << {x, y + 1};
		}
		if (x > 0 and grid[y][x - 1] != 0) {
			neighbors << {x - 1, y};
		}
		if (x < grid_cols - 1 and grid[y][x + 1] != 0) {
			neighbors << {x + 1, y};
		}
		
		return neighbors;
	}
}

grid cell height: grid_rows width: grid_cols {
	bool is_wall <- false;
	bool is_start <- false;
	bool is_goal <- false;
	bool is_explored <- false;
	bool is_in_frontier <- false;
	bool is_in_path <- false;
	
	aspect default {
		if (is_wall) {
			draw box(1, 1, 2) color: #black;
		} else if (is_start) {
			draw box(1, 1, 0.5) color: #green;
			draw sphere(0.4) at: {location.x, location.y, 1.0} color: #white;
		} else if (is_goal) {
			draw box(1, 1, 0.5) color: #red;
			draw sphere(0.4) at: {location.x, location.y, 1.0} color: #white;
		} else if (is_in_path) {
			draw box(1, 1, 0.8) color: #green;
		} else if (is_in_frontier) {
			draw box(1, 1, 0.4) color: #orange;
		} else if (is_explored) {
			draw box(1, 1, 0.2) color: #lightblue;
		} else {
			draw shape color: #white;
		}
	}
}

experiment main_visualization type: gui {
	parameter "Algorithm" var: algorithm_type <- "A* Euclidean" among: ["Dijkstra", "Greedy", "A* Euclidean", "A* Manhattan", "Weighted A*"];
	
	output {
		display main_display type: 3d {
			species cell aspect: default;
		}
		
		monitor "Algorithm" value: algorithm_type;
		monitor "Path Found" value: world.path_found;
		monitor "Path Cost" value: world.path_cost;
		monitor "Nodes Expanded" value: world.nodes_expanded;
		monitor "Search Cycles" value: cycle;
	}
}
