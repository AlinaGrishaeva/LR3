package main

import (
	"os"
	"testing"
)

func TestDemoProgram(t *testing.T) {
	main()
	if _, err := os.Stat("array.json"); err != nil {
		t.Fatalf("demo did not create array.json: %v", err)
	}
	if err := os.Remove("array.json"); err != nil {
		t.Fatal(err)
	}
}
