import React from 'react';
import { Line } from 'react-chartjs-2';

const CameraStatus = ({ cameraData, timestamps }) => {
    const data = {
        labels: timestamps,
        datasets: [
            {
                label: 'Camera Working (1 = working, 0 = not working)',
                data: cameraData,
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
                    text: 'Working (1 = working, 0 = not working)',
                },

            },
        },
    };

    return <Line data={data} options={options} />;
};

export default CameraStatus;