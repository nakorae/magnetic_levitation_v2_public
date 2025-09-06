using CSV
using DataFrames
using Plots
using Printf

mean(x) = sum(x) / length(x)

data = CSV.read("./log/log.csv", DataFrame)
n = size(data)[1]
X = hcat(ones(n), Matrix(data[:, 1:4]))
y = Matrix(data[:, 5:7])
a = X \ y
open("./result/result.txt", "w") do f
	@printf(f, "Correction Corx(%f,%f,%f,%f,%f);\n", a[:,1]...)
	@printf(f, "Correction Cory(%f,%f,%f,%f,%f);\n", a[:,2]...)
	@printf(f, "Correction Corz(%f,%f,%f,%f,%f);\n", a[:,3]...)
end

#決定係数とかもういいや

# let
# 	p1 = plot()
# 	p2 = plot()
# 	for i in 0:3
# 		data = CSV.read("./log/log$i.csv", DataFrame)
# 		n = size(data)[1]
# 		X = hcat(ones(n), Matrix(data[:, 1:4]))
# 		y = data[:, 5]
# 		a = X \ y

# 		ŷ = X * a

# 		R² = 1 - sum((ŷ .- y).^2) / sum((y .- mean(y)).^2) 

# 		plot!(p1, data[:, 5])
# 		plot!(p2, data[:, i+1])
# 		println("$i: ")
# 		println(a)
# 		println("R² = $R²")
# 		println("")


# 		p = plot(y)
# 		plot!(ŷ)
# 		savefig(p, "./result/$i.png")
# 	end
# 	savefig(p1, "./result/p1.png")
# 	savefig(p2, "./result/p2.png")
# end
