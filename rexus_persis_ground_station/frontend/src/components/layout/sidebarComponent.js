import React from 'react';
import {Menu, MenuItem, ProSidebar, SidebarContent, SidebarFooter, SidebarHeader} from 'react-pro-sidebar';
import {FaAngleDoubleLeft, FaAngleDoubleRight, FaRocket, FaTachometerAlt, FaVial, FaWrench,FaCamera} from 'react-icons/fa';
import {Link} from 'react-router-dom';
import {postToRocket} from '../controller';
import '././sidebarComponent.scss';

const SidebarComponent = ({
                              collapsed,
                              toggled,
                              handleToggleSidebar,
                              handleCollapsedChange
                          }) => {
    const handlePostToRocket = async (description) => {
        const confirmation = prompt(`Are you sure you want to set ${description}? Type "yes" to confirm.`);
        if (confirmation !== 'yes') {
            alert('Action cancelled.');
            return;
        }
         await postToRocket(description, 0);
    };

    return (
        <ProSidebar
            collapsed={collapsed}
            toggled={toggled}
            onToggle={handleToggleSidebar}
            breakPoint="md"
        >
            <SidebarHeader>
                <Menu iconShape="circle">
                    {collapsed ? (
                        <MenuItem
                            icon={<FaAngleDoubleRight/>}
                            onClick={handleCollapsedChange}
                        ></MenuItem>
                    ) : (
                        <MenuItem
                            suffix={<FaAngleDoubleLeft/>}
                            onClick={handleCollapsedChange}
                        >
                            <div
                                style={{
                                    padding: '9px',
                                    textTransform: 'uppercase',
                                    fontWeight: 'bold',
                                    fontSize: 30,
                                    letterSpacing: '1px'
                                }}
                            >
                                PERSIS
                            </div>
                        </MenuItem>
                    )}
                </Menu>
            </SidebarHeader>
            <SidebarContent>
                <Menu iconShape="circle">
                    <MenuItem icon={<FaTachometerAlt/>}>
                        <Link to="/dashboard">Dashboard</Link>
                    </MenuItem>
                    <MenuItem icon={<FaVial/>}>
                        <Link to="/testing">Testing</Link>
                    </MenuItem>
                    <MenuItem icon={<FaCamera />}>
                        <Link to="/thermal">Thermal</Link>
                    </MenuItem>
                </Menu>
            </SidebarContent>
            <SidebarFooter>
                <Menu iconShape="circle">
                    <MenuItem icon={<FaRocket/>} onClick={() => handlePostToRocket("SetFlightMode")}>
                        Flight Mode
                    </MenuItem>
                    <MenuItem icon={<FaWrench/>} onClick={() => handlePostToRocket("SetTestMode")}>
                        Test Mode
                    </MenuItem>
                </Menu>
            </SidebarFooter>
        </ProSidebar>
    );
};

export default SidebarComponent;