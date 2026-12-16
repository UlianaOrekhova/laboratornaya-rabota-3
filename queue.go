package ds

type QueueData struct {
	list SSpisok
}

func (q *QueueData) Push(value string) {
	q.list.PushBack(value)
}

func (q *QueueData) Peek() (string, bool) {
	if q.list.head == nil {
		return "", false
	}
	return q.list.head.info, true
}

func (q *QueueData) Pop() (string, bool) {
	value, ok := q.Peek()
	if ok {
		q.list.EraseValue(value)
	}
	return value, ok
}

func (q *QueueData) Empty() bool {
	return q.list.Length() == 0
}

func (q *QueueData) Items() []string {
	return q.list.Items()
}

func (q *QueueData) SetItems(items []string) {
	q.list.SetItems(items)
}
