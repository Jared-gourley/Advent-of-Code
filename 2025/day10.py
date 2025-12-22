import sys
from mip import Model, xsum, minimize, INTEGER

'''
This problem is a MIXED INTEGER PROGRAMMING problem. We can equate this problem
into MIP and then use existing solver algorithms to return the solution!
'''


totalButtonPresses = 0

while True:
    buttonMap = {}

    #  ============= Input reading boilerplate ==================
    line = sys.stdin.readline()
    if line == '':
        break

    # Strip newline from 'line' here
    line = line.replace('\n', '')

    idx = line.index(']')
    manualStr = line[1:idx]
    manual = set()
    for i, char in enumerate(manualStr):
        if char == '#':
            manual.add(str(i))

    buttons = []
    while (start := line.find('(')) != -1:
        end = line.find(')')
        snippet = line[start + 1 : end]
        button = set(snippet.split(','))
        buttons.append(button)
        line = line[end + 1 :]

    idx = line.index('{')
    joltsStr = line[idx + 1 : -1]
    requiredJolts = joltsStr.split(',')
    # ==========================================================

    numButtons = len(buttons)
    numMachines = len(requiredJolts)

    # ===========  Solve the Mixed Integer Programming problem ===============
    m = Model()

    # Variables - number of times we want to press each button
    x = [ m.add_var(var_type=INTEGER, lb=0) for i in range(numButtons)]

    # Constraints - The sum of all button presses that increment machine i must equal requiredJolts[i]
    # - this leaves us with `numMachines` constraints
    for machineNum in range(numMachines):
        relevantIndices = []
        for buttonIdx in range(numButtons):
            if str(machineNum) in buttons[buttonIdx]:
                relevantIndices.append(buttonIdx)

        m += xsum(x[i] for i in relevantIndices) == int(requiredJolts[machineNum])

    # Set the objective function - minimize amount of buttons pressed (the sum of input variables)
    m.objective = minimize(xsum(x[i] for i in range(numButtons)))

    m.optimize()
    # ========================================================================

    buttonsPressed = 0
    for xi in x:
        buttonsPressed += xi.x
    totalButtonPresses += buttonsPressed


print(totalButtonPresses)
