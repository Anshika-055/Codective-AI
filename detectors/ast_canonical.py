import ast

class CanonicalAST(ast.NodeTransformer):
    def __init__(self):
        self.var_id = 0
        self.map = {}

    def _name(self, name):
        if name not in self.map:
            self.map[name] = f"v{self.var_id}"
            self.var_id += 1
        return self.map[name]

    def visit_Name(self, node):
        node.id = self._name(node.id)
        return node

def canonical_ast(code):
    tree = ast.parse(code)
    CanonicalAST().visit(tree)
    return ast.dump(tree)
