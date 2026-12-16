package ds

type dNode struct {
	info string
	next *dNode
	prev *dNode
}

type DSpisok struct {
	head  *dNode
	tail  *dNode
	count int
}

func (d *DSpisok) findNode(value string) *dNode {
	current := d.head
	for current != nil && current.info != value {
		current = current.next
	}
	return current
}

func (d *DSpisok) PushFront(value string) {
	node := &dNode{info: value, next: d.head}
	if d.head == nil {
		d.tail = node
	} else {
		d.head.prev = node
	}
	d.head = node
	d.count++
}

func (d *DSpisok) PushBack(value string) {
	node := &dNode{info: value, prev: d.tail}
	if d.tail == nil {
		d.head = node
	} else {
		d.tail.next = node
	}
	d.tail = node
	d.count++
}

func (d *DSpisok) InsertBefore(target, value string) bool {
	current := d.findNode(target)
	if current == nil {
		return false
	}
	if current == d.head {
		d.PushFront(value)
		return true
	}
	node := &dNode{info: value, next: current, prev: current.prev}
	current.prev.next = node
	current.prev = node
	d.count++
	return true
}

func (d *DSpisok) EraseValue(value string) bool {
	current := d.findNode(value)
	if current == nil {
		return false
	}
	if current.prev == nil {
		d.head = current.next
	} else {
		current.prev.next = current.next
	}
	if current.next == nil {
		d.tail = current.prev
	} else {
		current.next.prev = current.prev
	}
	d.count--
	return true
}

func (d *DSpisok) Contains(value string) bool {
	return d.findNode(value) != nil
}

func (d *DSpisok) Length() int {
	return d.count
}

func (d *DSpisok) Reversed() []string {
	var result []string
	for current := d.tail; current != nil; current = current.prev {
		result = append(result, current.info)
	}
	return result
}

func (d *DSpisok) Items() []string {
	var result []string
	for current := d.head; current != nil; current = current.next {
		result = append(result, current.info)
	}
	return result
}

func (d *DSpisok) SetItems(items []string) {
	*d = DSpisok{}
	for _, item := range items {
		d.PushBack(item)
	}
}
