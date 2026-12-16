package ds

import "slices"

type ArrayData struct {
	items []string
}

func (a *ArrayData) PushBack(value string) {
	a.items = append(a.items, value)
}

func (a *ArrayData) InsertAt(index int, value string) bool {
	if index < 0 || index > len(a.items) {
		return false
	}
	a.items = slices.Insert(a.items, index, value)
	return true
}

func (a *ArrayData) GetAt(index int) (string, bool) {
	if index < 0 || index >= len(a.items) {
		return "", false
	}
	return a.items[index], true
}

func (a *ArrayData) SetAt(index int, value string) bool {
	if index < 0 || index >= len(a.items) {
		return false
	}
	a.items[index] = value
	return true
}

func (a *ArrayData) EraseAt(index int) bool {
	if index < 0 || index >= len(a.items) {
		return false
	}
	a.items = slices.Delete(a.items, index, index+1)
	return true
}

func (a *ArrayData) Length() int {
	return len(a.items)
}

func (a *ArrayData) Items() []string {
	return slices.Clone(a.items)
}

func (a *ArrayData) SetItems(items []string) {
	a.items = slices.Clone(items)
}
