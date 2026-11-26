package structures

type Array struct{ items []string }

func (a *Array) Push(value string) { a.items = append(a.items, value) }
func (a *Array) Insert(index int, value string) bool {
	if index < 0 || index > len(a.items) {
		return false
	}
	a.items = append(a.items, "")
	copy(a.items[index+1:], a.items[index:])
	a.items[index] = value
	return true
}
func (a *Array) Remove(index int) bool {
	if index < 0 || index >= len(a.items) {
		return false
	}
	a.items = append(a.items[:index], a.items[index+1:]...)
	return true
}
func (a *Array) Get(index int) (string, bool) {
	if index < 0 || index >= len(a.items) {
		return "", false
	}
	return a.items[index], true
}
func (a *Array) Set(index int, value string) bool {
	if index < 0 || index >= len(a.items) {
		return false
	}
	a.items[index] = value
	return true
}
func (a *Array) Values() []string { return append([]string(nil), a.items...) }
func (a *Array) Clear()           { a.items = nil }
