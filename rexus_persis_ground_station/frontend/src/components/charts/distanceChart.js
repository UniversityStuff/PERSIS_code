import React from 'react';
import { Line } from 'react-chartjs-2';

const DistanceChart = ({ distanceData, timestamps }) => {
    const data = {
        labels: timestamps,
        datasets: [
            {
                label: 'Distance',
                data: distanceData,
                fill: false,
                backgroundColor: 'rgba(255,159,64,0.4)',
                borderColor: 'rgba(255,159,64,1)',
            },
        ],
    };

    const options = {
        animation: false,
        scales: {
            x: {
                title: {
                    display: true,
                    text: 'Time (ms)',
                },
            },
            y: {
                title: {
                    display: true,
                    text: 'Distance (mm)',
                },
                min: 0,
                max: 100,
            },

        },
    };

    return <Line data={data} options={options} />;
};

export default DistanceChart;