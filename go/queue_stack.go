package structures

type Queue struct{ items []string }

func (q *Queue) Push(value string) { q.items = append(q.items, value) }
func (q *Queue) Pop() (string, bool) {
	if len(q.items) == 0 {
		return "", false
	}
	value := q.items[0]
	q.items = q.items[1:]
	return value, true
}
func (q *Queue) Values() []string { return append([]string(nil), q.items...) }
func (q *Queue) Clear()           { q.items = nil }

type Stack struct{ items []string }

func (s *Stack) Push(value string) { s.items = append(s.items, value) }
func (s *Stack) Pop() (string, bool) {
	if len(s.items) == 0 {
		return "", false
	}
	last := len(s.items) - 1
	value := s.items[last]
	s.items = s.items[:last]
	return value, true
}
func (s *Stack) Values() []string {
	result := make([]string, len(s.items))
	for i := range s.items {
		result[i] = s.items[len(s.items)-1-i]
	}
	return result
}
func (s *Stack) Clear() { s.items = nil }
