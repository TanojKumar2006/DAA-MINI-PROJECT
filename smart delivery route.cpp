import math
import matplotlib.pyplot as plt
import networkx as nx

# -------------------------------
# 1. DISTANCE FUNCTION
# -------------------------------
def distance(p1, p2):
    return math.sqrt((p1[1] - p2[1])**2 + (p1[2] - p2[2])**2)

# -------------------------------
# 2. BUILD GRAPH
# -------------------------------
def build_graph(locations):
    graph = {}
    for i in range(len(locations)):
        graph[locations[i][0]] = {}
        for j in range(len(locations)):
            if i != j:
                d = distance(locations[i], locations[j])
                graph[locations[i][0]][locations[j][0]] = d
    return graph

# -------------------------------
# 3. DIJKSTRA ALGORITHM
# -------------------------------
def dijkstra(graph, start):
    dist = {node: float('inf') for node in graph}
    prev = {node: None for node in graph}
    dist[start] = 0
    unvisited = list(graph.keys())

    while unvisited:
        current = min(unvisited, key=lambda node: dist[node])
        unvisited.remove(current)

        for neighbor, weight in graph[current].items():
            new_dist = dist[current] + weight
            if new_dist < dist[neighbor]:
                dist[neighbor] = new_dist
                prev[neighbor] = current

    return dist, prev

# -------------------------------
# 4. TSP USING NEAREST NEIGHBOR
# -------------------------------
def tsp_dijkstra(graph, start):
    unvisited = set(graph.keys())
    unvisited.remove(start)

    route = [start]
    total_distance = 0
    current = start

    while unvisited:
        dist, _ = dijkstra(graph, current)

        next_node = min(unvisited, key=lambda node: dist[node])
        total_distance += dist[next_node]

        route.append(next_node)
        unvisited.remove(next_node)
        current = next_node

    # Return to warehouse
    dist, _ = dijkstra(graph, current)
    total_distance += dist[start]
    route.append(start)

    return route, total_distance

# -------------------------------
# 5. VISUALIZATION FUNCTION
# -------------------------------
def visualize(locations, route):
    G = nx.Graph()
    pos = {}

    for loc in locations:
        name, x, y = loc
        G.add_node(name)
        pos[name] = (x, y)

    for i in range(len(locations)):
        for j in range(i + 1, len(locations)):
            d = distance(locations[i], locations[j])
            G.add_edge(locations[i][0], locations[j][0], weight=round(d, 2))

    plt.figure()

    nx.draw(G, pos, with_labels=True)
    labels = nx.get_edge_attributes(G, 'weight')
    nx.draw_networkx_edge_labels(G, pos, edge_labels=labels)

    # Highlight route
    path_edges = list(zip(route, route[1:]))
    nx.draw_networkx_edges(G, pos, edgelist=path_edges, width=3)

    plt.title("Smart Delivery Route Optimizer")
    plt.show()

# -------------------------------
# SAFE INPUT FUNCTIONS
# -------------------------------
def get_int(prompt):
    while True:
        try:
            return int(input(prompt))
        except ValueError:
            print("? Please enter a valid integer!")

def get_float(prompt):
    while True:
        try:
            return float(input(prompt))
        except ValueError:
            print("? Please enter a valid number!")

# -------------------------------
# 6. MAIN PROGRAM
# -------------------------------
def main():
    print("?? SMART DELIVERY ROUTE OPTIMIZER\n")

    locations = [("Warehouse", 0, 0)]

    n = get_int("Enter number of delivery locations: ")

    for i in range(n):
        name = input(f"\nEnter name of location {i+1}: ")

        x = get_float("Enter x coordinate: ")
        y = get_float("Enter y coordinate: ")

        locations.append((name, x, y))

    graph = build_graph(locations)

    route, total_distance = tsp_dijkstra(graph, "Warehouse")

    print("\n?? Optimal Delivery Route:")
    print(" -> ".join(route))

    print("\n?? Total Distance:", round(total_distance, 2), "units")

    est_time = total_distance * 2
    print("? Estimated Time:", round(est_time, 2), "minutes")

    visualize(locations, route)

# -------------------------------
# RUN PROGRAM
# -------------------------------
if __name__ == "__main__":
    main()
