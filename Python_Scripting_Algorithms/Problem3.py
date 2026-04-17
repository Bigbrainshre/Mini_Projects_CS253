# Importing  libraries 
import heapq




# Function to find the shortest safe route using dijkstras algorithm
def find_safe_route(graph, start, end, blocked_nodes):

    # if the start or end is blocked there is no path
    if start in blocked_nodes or end in blocked_nodes:

        return ([], -1)



    # Number of nodes in the graph
    n = len(graph)

    # Priority queue or heap for dijkstra
    pq = [(0, start, [start])]



    # Dictionary to track the minimum time to reach each node
    min_times = {i: float('inf') for i in range(n)}

    min_times[start] = 0



    # converting blocked nodes to a set for faster lookup
    blocked_set = set(blocked_nodes)



    # While there is still unreached points
    while pq:

        # popping the node with the shortest time
        current_time, current_node, path = heapq.heappop(pq)



        # If we have reached the destination
        if current_node == end:

            return (path, current_time)



        # If we already found a faster way here we skip
        if current_time > min_times[current_node]:

            continue



        # checking all the neighbors
        for neighbor, travel_time in enumerate(graph[current_node]):

            # If there is a path and it is not blocked
            if travel_time > 0 and neighbor not in blocked_set:

                new_time = current_time + travel_time



                # If this new path is faster we update and push to queue
                if new_time < min_times[neighbor]:

                    min_times[neighbor] = new_time

                    heapq.heappush(pq, (new_time, neighbor, path + [neighbor]))



    # if the queue is empty and we haven't returned then no path exists
    return ([], -1)

