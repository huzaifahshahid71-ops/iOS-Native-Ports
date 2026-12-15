import ast
import inspect
from matching import source_tree


def compose_unit(reference, manifest, source, candidate):
    tree = ast.parse(inspect.getsource(source_tree.compose))
    function = tree.body[0]
    function.name = 'private_compose_unit'
    for node in ast.walk(function):
        if isinstance(node, ast.For) and ast.unparse(node.iter) == "manifest['units']":
            node.body.insert(1, ast.parse('if source not in objects:\n    continue').body[0])
    ast.fix_missing_locations(tree)
    scope = dict(vars(source_tree))
    exec(compile(tree, '<private-unit-harness>', 'exec'), scope)
    result = scope['private_compose_unit'](reference, manifest, {source: candidate})
    return result[3]
