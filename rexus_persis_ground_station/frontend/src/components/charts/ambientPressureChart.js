import React from 'react';
import { Line } from 'react-chartjs-2';

const AmbientPressureChart = ({ pressureData, timestamps }) => {
    const data = {
        labels: timestamps,
        datasets: [
            {
                label: 'Ambient Pressure',
                data: pressureData,
                borderColor: 'rgba(75, 192, 192, 1)',
                backgroundColor: 'rgba(75, 192, 192, 0.2)',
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
                    text: 'Pressure (mbar)',
                },
            },
        },
    };

    return <Line data={data} options={options} />;
};

export default AmbientPressureChart;