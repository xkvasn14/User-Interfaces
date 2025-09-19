// TODO: Find ideal filter size
#define FILTER_SIZE 3

class SensorFilter {

    private:

        float tempDistances1[FILTER_SIZE];
        float tempDistances2[FILTER_SIZE];

        int distanceCounter = 0;


    public:

        SensorFilter();

        void addDistances(float dist1, float dist2);

        float getAvgDistance1();
        float getAvgDistance2();


};