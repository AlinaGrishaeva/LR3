package structures

type treeNode struct {
	value       string
	height      int
	left, right *treeNode
}
type AVLTree struct{ root *treeNode }

func nodeHeight(n *treeNode) int {
	if n == nil {
		return 0
	}
	return n.height
}
func updateHeight(n *treeNode) {
	left, right := nodeHeight(n.left), nodeHeight(n.right)
	if left > right {
		n.height = left + 1
	} else {
		n.height = right + 1
	}
}
func balanceFactor(n *treeNode) int { return nodeHeight(n.right) - nodeHeight(n.left) }
func rotateRight(p *treeNode) *treeNode {
	q := p.left
	p.left = q.right
	q.right = p
	updateHeight(p)
	updateHeight(q)
	return q
}
func rotateLeft(p *treeNode) *treeNode {
	q := p.right
	p.right = q.left
	q.left = p
	updateHeight(p)
	updateHeight(q)
	return q
}
func balance(n *treeNode) *treeNode {
	updateHeight(n)
	if balanceFactor(n) == 2 {
		if balanceFactor(n.right) < 0 {
			n.right = rotateRight(n.right)
		}
		return rotateLeft(n)
	}
	if balanceFactor(n) == -2 {
		if balanceFactor(n.left) > 0 {
			n.left = rotateLeft(n.left)
		}
		return rotateRight(n)
	}
	return n
}
func insertNode(n *treeNode, value string) (*treeNode, bool) {
	if n == nil {
		return &treeNode{value: value, height: 1}, true
	}
	var added bool
	if value < n.value {
		n.left, added = insertNode(n.left, value)
	} else if value > n.value {
		n.right, added = insertNode(n.right, value)
	} else {
		return n, false
	}
	return balance(n), added
}
func (t *AVLTree) Insert(value string) bool {
	var added bool
	t.root, added = insertNode(t.root, value)
	return added
}
func (t *AVLTree) Find(value string) bool {
	for n := t.root; n != nil; {
		if value == n.value {
			return true
		}
		if value < n.value {
			n = n.left
		} else {
			n = n.right
		}
	}
	return false
}
func collectTree(n *treeNode, result *[]string) {
	if n == nil {
		return
	}
	collectTree(n.left, result)
	*result = append(*result, n.value)
	collectTree(n.right, result)
}
func (t *AVLTree) Values() []string { var result []string; collectTree(t.root, &result); return result }
func (t *AVLTree) Clear()           { t.root = nil }
