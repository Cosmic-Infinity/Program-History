/**
 * Dense 3D A* Pathfinding Visualization
 * Designed to challenge Greedy-first algorithms with high-density obstacles
 */

model Pathfinding3DDense

global {
	// 3D Grid dimensions (increased for more complexity)
	int size <- 30;
	geometry shape <- cube(size); 
	
	// Start and goal positions far apart
	point start_pos <- {2.5, 2.5, 2.5};
	point goal_pos <- {27.5, 27.5, 27.5};
	
	// Algorithm parameters
	string algorithm_type <- "Greedy" among: ["Dijkstra", "Greedy", "A* Euclidean", "A* Manhattan"];
	string old_algorithm <- "Greedy";
	float weight_g <- 0.0;
	float weight_h <- 1.0;
	
	// State
	bool search_active <- true;
	bool path_found <- false;
	list<map> open_list <- [];
	map<string, float> best_g;
	map<string, point> came_from;
	map<string, bool> is_wall;
	
	// Statistics
	int nodes_expanded <- 0;
	float path_cost <- 0.0;
	
	// Visualization Toggle
	bool show_walls <- true;
	
	// Wall density parameter
	float wall_density <- 0.4;
	float _old_density <- 0.4;
	
	init {
		do generate_map;
		do reset_search;
	}
	
	action generate_map {
		is_wall <- [:] ;
		loop x from: 0 to: size - 1 {
			loop y from: 0 to: size - 1 {
				loop z from: 0 to: size - 1 {
					if (flip(wall_density)) {
						is_wall[string(x)+","+string(y)+","+string(z)] <- true;
					}
				}
			}
		}
		
		// Ensure start and goal (and neighbors) are clear
		loop dx from: -1 to: 1 {
			loop dy from: -1 to: 1 {
				loop dz from: -1 to: 1 {
					is_wall[pos_key(start_pos + {dx,dy,dz})] <- false;
					is_wall[pos_key(goal_pos + {dx,dy,dz})] <- false;
				}
			}
		}
		
		ask wall { do die; }
		loop k over: is_wall.keys {
			if (is_wall[k]) {
                list<string> parts <- k split_with ",";
				create wall {
					location <- {int(parts[0]) + 0.5, int(parts[1]) + 0.5, int(parts[2]) + 0.5};
				}
			}
		}
	}
	
	action reset_search {
		search_active <- true;
		path_found <- false;
		nodes_expanded <- 0;
		path_cost <- 0.0;
		open_list <- [];
		best_g <- [];
		came_from <- [];
		
		switch algorithm_type {
			match "Dijkstra" { weight_g <- 1.0; weight_h <- 0.0; }
			match "Greedy" { weight_g <- 0.0; weight_h <- 1.0; }
			match "A* Euclidean" { weight_g <- 1.0; weight_h <- 1.0; }
			match "A* Manhattan" { weight_g <- 1.0; weight_h <- 1.0; }
		}
		
		// Initialize search
		float h <- calculate_h(start_pos, goal_pos);
		float f <- weight_g * 0.0 + weight_h * h;
		open_list << ["pos"::start_pos, "g"::0.0, "h"::h, "f"::f];
		best_g[pos_key(start_pos)] <- 0.0;
		
		ask visualizer { do die; }
		create visualizer { location <- start_pos; type <- "start"; }
		create visualizer { location <- goal_pos; type <- "goal"; }
	}
	
	reflex search_step when: search_active and open_list != nil and length(open_list) > 0 {
		int best_idx <- 0;
		float min_f <- float(open_list[0]["f"]);
		
		int len <- length(open_list);
		if (len > 1) {
			loop i from: 1 to: len - 1 {
				if float(open_list[i]["f"]) < min_f {
					min_f <- float(open_list[i]["f"]);
					best_idx <- i;
				}
			}
		}
		
		map current <- open_list[best_idx];
		remove index: best_idx from: open_list;
		point cur_pos <- point(current["pos"]);
		
		if (cur_pos = goal_pos) {
			path_found <- true;
			search_active <- false;
			path_cost <- float(current["g"]);
			do reconstruct_path(cur_pos);
			do pause;
			return;
		}
		
		nodes_expanded <- nodes_expanded + 1;
		
		// Create exploration visualizer
		if (nodes_expanded mod 10 = 0) {
			create visualizer {
				location <- cur_pos;
				type <- "explored";
			}
		}
		
		list<point> neighbors <- [
			{cur_pos.x+1, cur_pos.y, cur_pos.z}, {cur_pos.x-1, cur_pos.y, cur_pos.z},
			{cur_pos.x, cur_pos.y+1, cur_pos.z}, {cur_pos.x, cur_pos.y-1, cur_pos.z},
			{cur_pos.x, cur_pos.y, cur_pos.z+1}, {cur_pos.x, cur_pos.y, cur_pos.z-1}
		];
		
		loop n over: neighbors {
			if (n.x >= 0 and n.x < size and n.y >= 0 and n.y < size and n.z >= 0 and n.z < size) {
				string k <- pos_key(n);
				if (!is_wall[k]) {
					float g <- float(current["g"]) + 1.0;
					if (best_g[k] = nil or g < float(best_g[k])) {
						best_g[k] <- g;
						came_from[k] <- cur_pos;
						float h <- calculate_h(n, goal_pos);
						float f <- weight_g * g + weight_h * h;
						open_list << ["pos"::n, "g"::g, "h"::h, "f"::f];
					}
				}
			}
		}
	}
	
	reflex check_failure when: search_active and (open_list = nil or length(open_list) = 0) {
		search_active <- false;
		write "NO PATH FOUND for " + algorithm_type + " after " + nodes_expanded + " nodes.";
		do pause;
	}
	
	reflex reset_on_change when: algorithm_type != old_algorithm or wall_density != _old_density {
		if (wall_density != _old_density) {
			_old_density <- wall_density;
			do generate_map;
		}
		old_algorithm <- algorithm_type;
		do reset_search;
	}

	action reconstruct_path(point end) {
		point curr <- end;
		loop while: curr != nil {
			create visualizer {
				location <- curr;
				type <- "path";
			}
			curr <- came_from[pos_key(curr)];
			if (curr = start_pos) { break; }
		}
	}
	
	string pos_key(point p) {
		return string(int(p.x)) + "," + string(int(p.y)) + "," + string(int(p.z));
	}
	
	float calculate_h(point a, point b) {
		return sqrt((a.x-b.x)^2 + (a.y-b.y)^2 + (a.z-b.z)^2);
	}
}

species wall {
	aspect default {
		draw box(1,1,1) color: rgb(40, 40, 40, 60); 
	}
}

species visualizer {
	string type;
	aspect default {
		if (type = "start") { draw sphere(0.8) color: rgb(0, 255, 0, 200); }
		else if (type = "goal") { draw sphere(0.8) color: rgb(255, 0, 0, 200); }
		else if (type = "explored") { draw sphere(0.3) color: rgb(255, 140, 0, 100); }
		else if (type = "path") { draw box(0.9,0.9,0.9) color: rgb(0, 255, 0, 180); }
	}
}

experiment DenseView3D type: gui {
	parameter "Algorithm" var: algorithm_type <- "Greedy";
	parameter "Show Walls" var: show_walls <- true;
	parameter "Wall Density" var: wall_density min: 0.0 max: 0.8;
	output {
		display Main3D type: 3d {
			species wall visible: show_walls;
			species visualizer;
			graphics "bounds" {
				draw world.shape wireframe: true color: #white;
			}
		}
		monitor "Nodes Expanded" value: nodes_expanded;
		monitor "Final Cost" value: path_cost;
		monitor "Status" value: path_found ? "Found! ✅" : (search_active ? "Searching..." : "Failed ❌") color: path_found ? #green : (search_active ? #orange : #red);
	}
}
