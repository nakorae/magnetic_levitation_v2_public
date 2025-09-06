package main

import (
	"fmt"
	"log"
	"os"
	"strings"

	"go.bug.st/serial"
)

func main() {
	ports, err := serial.GetPortsList()
    if len(ports) == 0 {
        log.Fatal("シリアルポートが見つからなかったよ")
    }	
	if err != nil {
		log.Fatal("シリアルポートが見つからなかったよ")
		log.Fatal(err)
	}
	mode := &serial.Mode{
		BaudRate: 115200,
	}
	port, err := serial.Open("COM4", mode)
	if err != nil {
		log.Fatal(err)
	}
	defer port.Close()
	buff := make([]byte, 100)
	f, err := os.Create("./log/log.csv")
	if err != nil {
		log.Fatal(err)
	}
	defer f.Close()
	for {
		n, err := port.Read(buff)
		if err != nil {
			log.Fatal(err)
			break
		}
		s := string(buff[:n])
		fmt.Printf("%v", s)
		_, err = f.Write(buff[:n])
		if err != nil {
			log.Fatal(err)
		}
		if strings.Contains(s, "\t") {
			break
		}
	}
}
