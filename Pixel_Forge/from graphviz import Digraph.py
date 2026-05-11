from graphviz import Digraph

# Create a new directed graph
dot = Digraph("PongGameUML", format="png")
dot.attr(rankdir="TB", size="8,10")
dot.attr("node", shape="record", style="filled", fillcolor="lightgray")

# Define classes with attributes and methods
classes = {
    "Game": """{Game| - state: GameState\\l- leftScore: int\\l- rightScore: int\\l- run: bool\\l|
    + init()\\l+ update()\\l+ checkGameOver()\\l+ draw()\\l+ resetBall()\\l}""",
    
    "Renderer": """{Renderer| - width: int\\l- height: int\\l- buffer: void*\\l|
    + initBuffer()\\l+ drawBackground()\\l+ drawBall()\\l+ drawPaddle()\\l+ drawScores()\\l+ displayFrame()\\l}""",
    
    "Ball": """{Ball| - x: float\\l- y: float\\l- vx: float\\l- vy: float\\l- radius: float\\l|
    + init(startX: float, startY: float, speed: float)\\l+ updatePosition()\\l+ checkCollision()\\l+ resetToCenter()\\l}""",
    
    "Player": """{Player| - score: int\\l- paddle: Paddle\\l|
    + update(input: InputState)\\l}""",
    
    "LeftPlayer": """{LeftPlayer| | + update(input: InputState)\\l}""",
    
    "RightPlayer": """{RightPlayer| | + update(input: InputState)\\l}""",
    
    "Paddle": """{Paddle| - x: float\\l- y: float\\l- width: float\\l- height: float\\l|
    + move()\\l+ followBall(ball: Ball)\\l}""",
    
    "InputState": """{InputState| - keyUp: bool\\l- keyDown: bool\\l|
    + updateKeyDown()\\l+ updateKeyUp()\\l}"""
}

# Add nodes to the diagram
for cls, label in classes.items():
    dot.node(cls, label)

# Define relationships
dot.edge("Game", "Renderer", label="uses")
dot.edge("Game", "Ball", label="uses")
dot.edge("Game", "LeftPlayer", label="uses")
dot.edge("Game", "RightPlayer", label="uses")

dot.edge("Player", "Paddle", label="has", arrowhead="diamond")
dot.edge("Ball", "Paddle", label="collides with", style="dashed")
dot.edge("Player", "LeftPlayer", arrowhead="onormal", label="inherits")
dot.edge("Player", "RightPlayer", arrowhead="onormal", label="inherits")

dot.edge("Game", "InputState", label="uses")
dot.edge("Player", "InputState", label="uses")

# Render file
output_path = "/mnt/data/pong_game_uml"
dot.render(output_path, cleanup=True)

output_path + ".png"
