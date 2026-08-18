import java.util.Random;

public class Mains {
    // rastrigin function parameters and space
    static double A = 10.0;
    static double MIN_Bound = -5.12;
    static double MAX_Bound = 5.12;

    // SA parameters
    static double initial_Tmp = 10000.0;
    static double cool_Rate = 0.995;
    static double min_Tmp = 0.0000001;

    public static void main(String[] args) {
        Random rand = new Random();

        // random starting point
        double currX = MIN_Bound + (MAX_Bound - MIN_Bound) * rand.nextDouble();
        double currY = MIN_Bound + (MAX_Bound - MIN_Bound) * rand.nextDouble();

        double currEnergy = rastrigin(currX, currY); // minimize this value

        double bestX = currX;
        double bestY = currY;
        double bstEnergy = currEnergy;

        double tmp = initial_Tmp;

        System.out.printf("Initial x: %.4f, y: %.4f, f(x,y): %.4f\n", currX, currY, currEnergy);

        while (tmp > min_Tmp) { // Optimization loop
            double neighborX = currX + (rand.nextDouble() - 0.5); // Perturbation slightly
            double neighborY = currY + (rand.nextDouble() - 0.5);

            // bound check
            neighborX = Math.max(MIN_Bound, Math.min(MAX_Bound, neighborX));
            neighborY = Math.max(MIN_Bound, Math.min(MAX_Bound, neighborY));

            double neighborEnergy = rastrigin(neighborX, neighborY);

            // acceptance Criteria
            if (acceptanceProbability(currEnergy, neighborEnergy, tmp) > rand.nextDouble()) {
                currX = neighborX;
                currY = neighborY;
                currEnergy = neighborEnergy;
            }

            if (currEnergy < bstEnergy) { // Keep track best solution found
                bestX = currX;
                bestY = currY;
                bstEnergy = currEnergy;
            }

            tmp *= cool_Rate;// cool down
        }

        System.out.println("\nFinished");
        System.out.printf("Best solution found: x = %.6f, y = %.6f\n", bestX, bestY);
        System.out.printf("With energy f(x,y) = %.6f\n", bstEnergy);
    }

    // 2D Rastrigin function
    public static double rastrigin(double x, double y) {
        return (A * 2) + (x * x - A * Math.cos(2 * Math.PI * x)) + (y * y - A * Math.cos(2 * Math.PI * y));
    }

    // Calculate acceptance probability
    public static double acceptanceProbability(double currEnergy, double newEnergy, double tmp) {
        if (newEnergy < currEnergy) { // solution better, accept immediately
            return 1.0;
        }
        return Math.exp((currEnergy - newEnergy) / tmp); // solution worse, calculate probability
    }
}
