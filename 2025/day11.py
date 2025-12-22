import sys
from collections import deque

class Node:
    def __init__(self, name):
        self.name = name
        self.connections = []
        self.numPaths = 0

    # Implement __eq__ and __hash__ to be usable in a set
    def __eq__(self, other):
        if not isinstance(other, Node):
            return False
        return self.name == other.name

    def __hash__(self):
        return hash(self.name)
    
    def __repr__(self):
        return f'Node "{self.name}"'
    
    def addConnection(self, node):
        if node not in self.connections:
            self.connections.append(node)


data = []
nodes = {}
pathsCache = {}

while True:
    #  ============= Input reading boilerplate ==================
    line = sys.stdin.readline()
    if line == "":
        break

    # Strip newline from 'line' here
    line = line.replace("\n", "")

    node = Node(line[0:3])
    nodes[line[0:3]] = node

    data.append(line)
    # ==========================================================

nodes['out'] = Node('out')
# 0 ways to get from node to out going through both dac and fft
# 0 ways to get from node to out going through dac but not fft
# 0 ways to get from node to out going through fft but not dac
# 1 way to get from node to out going through neither
pathsCache[nodes["out"]] = (0, 0, 0, 1)

for line in data:
    nodeName = line[0:3]
    line = line[5:]
    names = line.split()
    for connectionName in names:
        nodes[nodeName].addConnection(nodes[connectionName])

# print(nodes)


def countPaths(node):
    if node in pathsCache:
        return pathsCache[node]

    numPaths = (0, 0, 0, 0)
    for neighbour in node.connections:
        fullPaths, dacPaths, fftPaths, otherPaths = countPaths(neighbour)
        if node.name == "dac":
            fullPaths += fftPaths
            fftPaths = 0
            dacPaths += otherPaths
            otherPaths = 0
        if node.name == "fft":
            fullPaths += dacPaths
            dacPaths = 0
            fftPaths += otherPaths
            otherPaths = 0

        numPaths = (numPaths[0] + fullPaths, numPaths[1] + dacPaths, numPaths[2] + fftPaths, numPaths[3] + otherPaths)

    pathsCache[node] = numPaths
    return numPaths


print(countPaths(nodes['svr']))
print(pathsCache)
