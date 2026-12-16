#!/usr/bin/env julia
# Generates srp_Subramanyam_2022 raw instance data.
# Uses the Rostering type from the downloaded RobustOptLagrangianDual.jl package.
# Arguments: <repo_dir> <output_dir>

import Pkg
Pkg.activate(ARGS[1])
Pkg.instantiate()

using RobustOptLagrangianDual

function write_instance(r::Rostering, filepath::String)
    mkpath(dirname(filepath))
    open(filepath, "w") do io
        println(io, "I $(r.I)")
        println(io, "J $(r.J)")
        println(io, "T $(r.T)")
        println(io, "N $(r.N)")
        println(io, "FIXED_COST_REGULAR")
        for i in 1:r.I
            println(io, join(Int.(r.FixedCostRegular[i, :]), " "))
        end
        println(io, "FIXED_COST_PART_TIME")
        for j in 1:r.J
            println(io, join(Int.(r.FixedCostPartTime[j, :]), " "))
        end
        println(io, "HOURLY_COST_PART_TIME")
        for j in 1:r.J
            println(io, join(Int.(r.HourlyCostPartTime[j, :]), " "))
        end
        println(io, "MIN_SHIFTS_REGULAR")
        println(io, join(r.MinShiftsRegular, " "))
        println(io, "MAX_SHIFTS_REGULAR")
        println(io, join(r.MaxShiftsRegular, " "))
        println(io, "MIN_SHIFTS_PART_TIME")
        println(io, join(r.MinShiftsPartTime, " "))
        println(io, "MAX_SHIFTS_PART_TIME")
        println(io, join(r.MaxShiftsPartTime, " "))
        println(io, "PENALTY_COST")
        println(io, join(Int.(r.PenaltyCost), " "))
        println(io, "DEMAND_AVG")
        println(io, join(Int.(r.DemandAvg), " "))
        println(io, "DEMAND_DEV")
        println(io, join(repr.(r.DemandDev), " "))  # exact 0.05 * DemandAvg (not rounded)
    end
end

function main()
    if length(ARGS) < 2
        println(stderr, "Usage: julia generate.jl <repo_dir> <output_dir>")
        exit(1)
    end

    dest = ARGS[2]

    for (scale_demand, scale_time) in [(1, 1), (2, 2)]
        T = 21 * scale_time
        I = 12 * scale_demand
        J = 3 * scale_demand
        for seed in 0:9
            r = Rostering(1, scale_time, scale_demand, seed)
            name = "instance_srp_I$(I)_J$(J)_T$(T)__$(seed)"
            write_instance(r, joinpath(dest, name * ".txt"))
            println("Generated: $name")
        end
    end
end

main()
