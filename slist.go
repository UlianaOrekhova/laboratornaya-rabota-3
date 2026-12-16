package ds

type sNode struct {
	info string
	next *sNode
}

type SSpisok struct {
	head  *sNode
	tail  *sNode
	count int
}

func (s *SSpisok) PushFront(value string) {
	s.head = &sNode{info: value, next: s.head}
	if s.tail == nil {
		s.tail = s.head
	}
	s.count++
}

func (s *SSpisok) PushBack(value string) {
	node := &sNode{info: value}
	if s.tail == nil {
		s.head = node
	} else {
		s.tail.next = node
	}
	s.tail = node
	s.count++
}

func (s *SSpisok) InsertAfter(target, value string) bool {
	current := s.head
	for current != nil && current.info != target {
		current = current.next
	}
	if current == nil {
		return false
	}
	current.next = &sNode{info: value, next: current.next}
	if current == s.tail {
		s.tail = current.next
	}
	s.count++
	return true
}

func (s *SSpisok) EraseValue(value string) bool {
	var previous *sNode
	current := s.head
	for current != nil && current.info != value {
		previous = current
		current = current.next
	}
	if current == nil {
		return false
	}
	if previous == nil {
		s.head = current.next
	} else {
		previous.next = current.next
	}
	if current == s.tail {
		s.tail = previous
	}
	s.count--
	return true
}

func (s *SSpisok) Contains(value string) bool {
	for current := s.head; current != nil; current = current.next {
		if current.info == value {
			return true
		}
	}
	return false
}

func (s *SSpisok) Length() int {
	return s.count
}

func (s *SSpisok) Items() []string {
	var result []string
	for current := s.head; current != nil; current = current.next {
		result = append(result, current.info)
	}
	return result
}

func (s *SSpisok) SetItems(items []string) {
	*s = SSpisok{}
	for _, item := range items {
		s.PushBack(item)
	}
}
