package ds

type StackData struct {
	data ArrayData
}

func (s *StackData) Push(value string) {
	s.data.PushBack(value)
}

func (s *StackData) Peek() (string, bool) {
	return s.data.GetAt(s.data.Length() - 1)
}

func (s *StackData) Pop() (string, bool) {
	value, ok := s.Peek()
	if ok {
		s.data.EraseAt(s.data.Length() - 1)
	}
	return value, ok
}

func (s *StackData) Empty() bool {
	return s.data.Length() == 0
}

func (s *StackData) Items() []string {
	return s.data.Items()
}

func (s *StackData) SetItems(items []string) {
	s.data.SetItems(items)
}
