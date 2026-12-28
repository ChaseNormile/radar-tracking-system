#include "radar_sensor.h"
#include "tracker_manager.h"
#include <cmath>
#include <iostream>
#include <vector>
#include <stdexcept>

struct Errors {
    double raw = 0, filtered = 0;
    int count = 0;
    void add(double a, double b) {
        raw += a*a;
        filtered += b*b;
        ++count;
    }
};

int main() {
    Errors first, later, total;
    for (unsigned seed = 0; seed < 100; ++seed) {
        RadarSensor sensor(3.0, seed);
        TrackerManager manager(0.8, 0.2);
        std::vector<Target> targets{{1,0,0,10,5},{2,100,50,-5,2}};
        for (int i = 0; i < 100; ++i) {
            for (auto& t : targets) {
                auto m = sensor.measure(t, i * 5.0);
                manager.processRadarMeasurement(m);
                auto p = manager.getTracker(m.targetId);
                if (!p) throw std::runtime_error("Missing track");
                double a = std::hypot(m.measuredX-t.getX(), m.measuredY-t.getY());
                double b = std::hypot(p->getEstimatedX()-t.getX(), p->getEstimatedY()-t.getY());
                (i < 10 ? first : later).add(a,b);
                total.add(a,b);
                t.update(5.0);
            }
        }
    }
    std::cout << "samples,raw_rmse,tracker_rmse\n";
    for (auto e : {first, later, total})
        std::cout << e.count << ',' << std::sqrt(e.raw/e.count)
                  << ',' << std::sqrt(e.filtered/e.count) << '\n';
}
