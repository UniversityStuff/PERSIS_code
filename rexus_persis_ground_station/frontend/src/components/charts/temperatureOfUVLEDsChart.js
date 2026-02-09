import React from 'react';
import { Line } from 'react-chartjs-2';

const TemperatureOfUVLEDsChart = ({ temperatureData1, temperatureData2, timestamps }) => {
    const data = {
        labels: timestamps,
        datasets: [
            {
                label: 'Ablauf Ventil 4 (°C)',
                data: temperatureData1,
                borderColor: 'rgba(75, 192, 192, 1)',
                backgroundColor: 'rgba(75, 192, 192, 0.2)',
                fill: false,
            },
            {
                label: 'Umgebungstemperatur (°C)',
                data: temperatureData2,
                borderColor: 'rgba(192, 75, 75, 1)',
                backgroundColor: 'rgba(192, 75, 75, 0.2)',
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
                    text: 'Temperature (°C)',
                },
            },
        },
    };

    return <Line data={data} options={options} />;
};

export default TemperatureOfUVLEDsChart;