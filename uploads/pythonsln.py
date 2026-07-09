import heapq

def min_time_to_exit(grid, k):
    rows, cols = len(grid), len(grid[0])
    # Priority Queue stores: (current_time, r, c, remaining_k)
    # We use a min-heap to always explore the lowest time first
    pq = [(0, 0, 0, k)]
    
    # visited stores (r, c, remaining_k) -> min_time found so far
    # This prevents re-processing the same state with a higher time
    visited = {}

    while pq:
        time, r, c, rem_k = heapq.heappop(pq)

        # If we reached the goal, return time (first time found is the minimum)
        if r == rows - 1 and c == cols - 1:
            return time

        # Skip if we've been here with this many (or more) pickaxe charges in less time
        state = (r, c, rem_k)
        if state in visited and visited[state] <= time:
            continue
        visited[state] = time

        # Explore neighbors
        for dr, dc in [(0, 1), (0, -1), (1, 0), (-1, 0)]:
            nr, nc = r + dr, c + dc

            if 0 <= nr < rows and 0 <= nc < cols:
                new_k = rem_k
                cell = grid[nr][nc]
                
                # Determine travel time: 2 mins if starting FROM a 'G' cell
                travel_cost = 2 if grid[r][c] == 'G' else 1
                
                # Logic for Walls
                if cell == 1:
                    if new_k > 0:
                        new_k -= 1
                    else:
                        continue # Can't pass this wall
                
                # Logic for Gravity Wells (Refill k)
                if cell == 'G':
                    new_k = k
                
                new_state = (nr, nc, new_k)
                if new_state not in visited or visited[new_state] > time + travel_cost:
                    heapq.heappush(pq, (time + travel_cost, nr, nc, new_k))

    return -1 # Exit unreachable

# Test Case
grid = [
    [0, 1, 0, 0],
    [0, 1, 'G', 0],
    [0, 1, 1, 1],
    [0, 0, 0, 0]
]
print(f"Minimum time: {min_time_to_exit(grid, 1)}")