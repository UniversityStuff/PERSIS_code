import React, {useEffect, useState} from 'react';
import {BrowserRouter as Router, Route, Routes} from 'react-router-dom';
import Testing from './components/testing';
import Dashboard from './components/dashboard';
import Thermal from './components/thermal';
import {FaBars} from "react-icons/fa";
import SidebarComponent from "./components/layout/sidebarComponent";
import StatusIndicator from "./components/otherDashboardComponents/statusIndicator";
import {fetchStatus} from "./components/controller";

function App() {

    const [collapsed, setCollapsed] = useState(false);
    const [toggled, setToggled] = useState(false);
    const [corruption, setCorruption] = useState([]);
    const [state, setState] = useState([]);
    const [theme, setTheme] = useState('light');


    useEffect(() => {
        getStatus();
        document.documentElement.setAttribute('data-theme', theme);
        const interval = setInterval(() => {
            getStatus();
        } , 300);
        return () => clearInterval(interval);
    }, [theme]);


    const handleCollapsedChange = () => {
        setCollapsed(!collapsed);
    };
    const handleToggleSidebar = (value) => {
        setToggled(value);
    };
    const toggleTheme = () => {
        setTheme((prevTheme) => (prevTheme === 'light' ? 'dark' : 'light'));
    };

    const getStatus = async () => {
        const status = await fetchStatus();
        setCorruption(status.percentage_not_corrupted);
        setState(status.status);
    }

    return (<Router>
            <div className={`app ${toggled ? 'toggled' : ''}`}>

                <SidebarComponent
                    collapsed={collapsed}
                    toggled={toggled}
                    handleToggleSidebar={handleToggleSidebar}
                    handleCollapsedChange={handleCollapsedChange}
                />
                <main>
                    <div className="btn-toggle" onClick={() => handleToggleSidebar(true)}>
                        <FaBars/>
                    </div>

                    <Routes>
                        <Route path="/testing" element={<Testing/>}/>
                        <Route path="/dashboard" element={<Dashboard/>}/>
                        <Route path="/thermal" element={<Thermal/>}/>
                    </Routes>

                </main>
            </div>
            <StatusIndicator corruption={corruption} state={state} />
            <button className="toggle-theme-btn" onClick={toggleTheme}>
                Switch to {theme === 'light' ? 'Dark' : 'Light'} Mode
            </button>
        </Router>

    );
}

export default App;