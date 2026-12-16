package ds

import "slices"

type tNode struct {
	info  string
	left  *tNode
	right *tNode
}

type FullTree struct {
	root *tNode
}

func (t *FullTree) Insert(value string) {
	node := &tNode{info: value}
	if t.root == nil {
		t.root = node
		return
	}
	nodes := []*tNode{t.root}
	for i := 0; ; i++ {
		current := nodes[i]
		if current.left == nil {
			current.left = node
			return
		}
		if current.right == nil {
			current.right = node
			return
		}
		nodes = append(nodes, current.left, current.right)
	}
}

func (t *FullTree) Remove(value string) bool {
	values := t.Items()
	index := slices.Index(values, value)
	if index < 0 {
		return false
	}
	t.SetItems(slices.Delete(values, index, index+1))
	return true
}

func (t *FullTree) Contains(value string) bool {
	return slices.Contains(t.Items(), value)
}

func isFullNode(node *tNode) bool {
	if node == nil {
		return true
	}
	if (node.left == nil) != (node.right == nil) {
		return false
	}
	return isFullNode(node.left) && isFullNode(node.right)
}

func (t *FullTree) IsFull() bool {
	return isFullNode(t.root)
}

func (t *FullTree) Items() []string {
	var nodes []*tNode
	if t.root != nil {
		nodes = append(nodes, t.root)
	}
	var result []string
	for i := 0; i < len(nodes); i++ {
		current := nodes[i]
		result = append(result, current.info)
		if current.left != nil {
			nodes = append(nodes, current.left)
		}
		if current.right != nil {
			nodes = append(nodes, current.right)
		}
	}
	return result
}

func (t *FullTree) SetItems(items []string) {
	t.root = nil
	for _, item := range items {
		t.Insert(item)
	}
}
