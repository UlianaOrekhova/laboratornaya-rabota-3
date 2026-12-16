package ds

const tableSize = 101

type hNode struct {
	key   string
	value string
	next  *hNode
}

type HashTable struct {
	buckets [tableSize]*hNode
	count   int
}

func hashIndex(key string) int {
	var hash uint32
	for i := 0; i < len(key); i++ {
		hash = hash*31 + uint32(key[i])
	}
	return int(hash % tableSize)
}

func (h *HashTable) findNode(key string) *hNode {
	current := h.buckets[hashIndex(key)]
	for current != nil && current.key != key {
		current = current.next
	}
	return current
}

func (h *HashTable) Put(key, value string) {
	if node := h.findNode(key); node != nil {
		node.value = value
		return
	}
	index := hashIndex(key)
	h.buckets[index] = &hNode{key: key, value: value, next: h.buckets[index]}
	h.count++
}

func (h *HashTable) Get(key string) (string, bool) {
	node := h.findNode(key)
	if node == nil {
		return "", false
	}
	return node.value, true
}

func (h *HashTable) Remove(key string) bool {
	link := &h.buckets[hashIndex(key)]
	for *link != nil && (*link).key != key {
		link = &(*link).next
	}
	if *link == nil {
		return false
	}
	*link = (*link).next
	h.count--
	return true
}

func (h *HashTable) Length() int {
	return h.count
}

func (h *HashTable) Items() []string {
	var result []string
	for _, bucket := range h.buckets {
		for current := bucket; current != nil; current = current.next {
			result = append(result, current.key, current.value)
		}
	}
	return result
}

func (h *HashTable) SetItems(items []string) {
	*h = HashTable{}
	for i := 0; i+1 < len(items); i += 2 {
		h.Put(items[i], items[i+1])
	}
}
