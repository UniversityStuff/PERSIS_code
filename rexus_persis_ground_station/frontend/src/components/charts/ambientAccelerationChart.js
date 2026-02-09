import React from 'react';
import { Line } from 'react-chartjs-2';

const AmbientAccelerationChart = ({ accelerationDataX, accelerationDataY, accelerationDataZ, timestamps }) => {
    const data = {
        labels: timestamps,
        datasets: [
            {
                label: 'Acceleration X (m/s²)',
                data: accelerationDataX,
                borderColor: 'rgba(75, 192, 192, 1)',
                backgroundColor: 'rgba(75, 192, 192, 0.2)',
                fill: false,
            },
            {
                label: 'Acceleration Y (m/s²)',
                data: accelerationDataY,
                borderColor: 'rgba(192, 75, 75, 1)',
                backgroundColor: 'rgba(192, 75, 75, 0.2)',
                fill: false,
            },
            {
                label: 'Acceleration Z (m/s²)',
                data: accelerationDataZ,
                borderColor: 'rgba(75, 75, 192, 1)',
                backgroundColor: 'rgba(75, 75, 192, 0.2)',
                fill: false,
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
                    text: 'Acceleration (m/s²)',
                },
            },
        },
    };

    return <Line data={data} options={options} />;
};

export default AmbientAccelerationChart;