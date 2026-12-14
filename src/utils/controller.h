#ifndef CONTROLLER_H
#define CONTROLLER_H

#include <cmath>

struct Controller
{
    // Time management.  A controller may use its own time scale, and it
    // specifies how times are to be mapped to application time.
    enum class RepeatType
    {
        RT_CLAMP,
        RT_WRAP,
        RT_CYCLE
    };

    // Member access.
    RepeatType repeat_type = RepeatType::RT_CYCLE;
    double     min_time    = 0;
    double     max_time    = 1;
    double     phase       = 0;
    double     frequency   = 1;

    // Conversion from application time units to controller time units.
    // Derived classes may use this in their update routines.
    double getControlTime(double application_time) const
    {
        double control_time = frequency * application_time + phase;

        if(repeat_type == RepeatType::RT_CLAMP)
        {
            // Clamp the time to the [min,max] interval.
            if(control_time < min_time)
            {
                return min_time;
            }
            if(control_time > max_time)
            {
                return max_time;
            }
            return control_time;
        }

        double time_range = max_time - min_time;
        if(time_range > 0.0)
        {
            double multiples     = (control_time - min_time) / time_range;
            double integer_time  = std::floor(multiples);
            double fraction_time = multiples - integer_time;

            if(repeat_type == RepeatType::RT_WRAP)
            {
                return min_time + fraction_time * time_range;
            }

            // repeat_type == RT_CYCLE
            if((static_cast<int>(integer_time)) & 1)
            {
                // Go backward in time.
                return max_time - fraction_time * time_range;
            }
            else
            {
                // Go forward in time.
                return min_time + fraction_time * time_range;
            }
        }

        // The minimum and maximum times are the same, so return the minimum.
        return min_time;
    }
};

#endif
