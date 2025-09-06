using LibSerialPort


result = LibSerialPort.open("COM4", 115200) do sp
	result = ""
   	write(sp,"0")
   	while true
       s = read(sp) |> String
       if occursin("\e", s)
       	sleep(0.5)
		   break
       end
       print(s)
       result *= s
       sleep(0.001)
   end
   result
end

splitted_s = split.(split(result, "\n")[1:end-1], ",") |> stack
data = parse.(Float64, splitted_s[1:3, :])

X = hcat(data[1:2,:]', ones(length(data[1,:])))
y = data[3,:]
a = X \ y
@show a