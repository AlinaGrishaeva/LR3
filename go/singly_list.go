package structures

type singlyNode struct {
	value string
	next  *singlyNode
}
type SinglyList struct{ head *singlyNode }

func (l *SinglyList) PushHead(value string) { l.head = &singlyNode{value: value, next: l.head} }
func (l *SinglyList) PushTail(value string) {
	n := &singlyNode{value: value}
	if l.head == nil {
		l.head = n
		return
	}
	p := l.head
	for p.next != nil {
		p = p.next
	}
	p.next = n
}
func (l *SinglyList) Find(value string) bool {
	for p := l.head; p != nil; p = p.next {
		if p.value == value {
			return true
		}
	}
	return false
}
func (l *SinglyList) InsertAfter(target, value string) bool {
	for p := l.head; p != nil; p = p.next {
		if p.value == target {
			p.next = &singlyNode{value: value, next: p.next}
			return true
		}
	}
	return false
}
func (l *SinglyList) Remove(value string) bool {
	if l.head == nil {
		return false
	}
	if l.head.value == value {
		l.head = l.head.next
		return true
	}
	for p := l.head; p.next != nil; p = p.next {
		if p.next.value == value {
			p.next = p.next.next
			return true
		}
	}
	return false
}
func (l *SinglyList) Values() []string {
	var result []string
	for p := l.head; p != nil; p = p.next {
		result = append(result, p.value)
	}
	return result
}
func (l *SinglyList) Clear() { l.head = nil }
