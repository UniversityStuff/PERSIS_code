import React, {useEffect, useState} from 'react';
import {fetchUplinkData, postToRocket, clearUplinkData} from './controller';
import './testing.css';

const Testing = () => {
    const [motorSpeed, setMotorSpeed] = useState(0);
    const [motorSpeed2, setMotorSpeed2] = useState(0);
    const [motorSpeed3, setMotorSpeed3] = useState(0);
    const [motorSpeed4, setMotorSpeed4] = useState(0);
    const [motorSpeed5, setMotorSpeed5] = useState(0);
    const [uvLight, setUvLight] = useState(0);
    const [uplinkData, setUplinkData] = useState([]);

    const handleSpeedChange = (motor, setMotorSpeed, speed) => {
        setMotorSpeed(speed);
        postToRocket(motor, speed);
    };

    const handleClearUplinkData = () => {
        clearUplinkData().then(() => {
            setUplinkData([]);
        });
    };

    useEffect(() => {
        const interval = setInterval(() => {
            fetchUplinkData().then((data) => {
                setUplinkData(data);
            });
        }, 500);

        console.log(uplinkData);

        return () => clearInterval(interval);
    }, [uplinkData]);

    return (
        <div className="testing-container">
            <h1>Testing</h1>
            <div className="controls">
                <h2>Controls</h2>
                <div>
                    <input
                        type="number"
                        value={uvLight}
                        onChange={(e) => setUvLight(Number(e.target.value))}
                        placeholder="Set UV Light"
                    />
                    <button onClick={() => postToRocket("UVLED", uvLight)}>
                        &#x1F6BF; UV Light
                    </button>
                    <button onClick={() => handleSpeedChange("Lights", setUvLight, uvLight + 120)}>
                        +120
                    </button>
                    <button onClick={() => handleSpeedChange("Lights", setUvLight, 0)}>
                        0
                    </button>
                    <button onClick={() => handleSpeedChange("Lights", setUvLight, uvLight - 120)}>
                        -120
                    </button>
                </div>
                <div>
                    <button onClick={() => postToRocket("DeleteDataOnTeensy", 0)}>
                        &#x1F5D1; Delete Data On Teensy
                    </button>
                </div>
                <div>
                    <button onClick={() => postToRocket("EnableTof", 0)}>
                        &#x1F50D; Enable TOF
                    </button>
                </div>

            </div>
            <div className="uplink-data-container">
                <div className="uplink-data-header">
                    <h2>Uplink Data</h2>
                    <button onClick={handleClearUplinkData}>Clear</button>
                </div>
                <div className="uplink-data">
                    <ul>
                        {uplinkData.map((data) => (
                            <li key={data.timeStamp}>
                                <strong>ID:</strong> {data.dataId}, <strong>Status:</strong> {data.status}, <strong>Value:</strong> {data.value}
                            </li>
                        ))}
                    </ul>
                </div>
            </div>
        </div>
    );
}

export default Testing;