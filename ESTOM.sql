-- phpMyAdmin SQL Dump
-- version 5.2.2
-- https://www.phpmyadmin.net/
--
-- Host: localhost
-- Generation Time: Oct 14, 2025 at 05:24 PM
-- Server version: 10.11.14-MariaDB
-- PHP Version: 7.4.33

SET SQL_MODE = "NO_AUTO_VALUE_ON_ZERO";
START TRANSACTION;
SET time_zone = "+00:00";


/*!40101 SET @OLD_CHARACTER_SET_CLIENT=@@CHARACTER_SET_CLIENT */;
/*!40101 SET @OLD_CHARACTER_SET_RESULTS=@@CHARACTER_SET_RESULTS */;
/*!40101 SET @OLD_COLLATION_CONNECTION=@@COLLATION_CONNECTION */;
/*!40101 SET NAMES utf8mb4 */;

--
-- Database: `ESTOM`
--

-- --------------------------------------------------------

--
-- Table structure for table `BOM`
--

CREATE TABLE `BOM` (
  `ID` int(11) NOT NULL,
  `Progression` decimal(5,2) NOT NULL,
  `Couleur` tinyint(4) NOT NULL,
  `Joueur` varchar(20) NOT NULL,
  `Status` tinyint(4) NOT NULL,
  `Connected` tinyint(4) NOT NULL,
  `NbrCollision` tinyint(4) NOT NULL,
  `IPAddr` varchar(20) NOT NULL,
  `Collisions` text NOT NULL
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_520_ci;

--
-- Dumping data for table `BOM`
--

INSERT INTO `BOM` (`ID`, `Progression`, `Couleur`, `Joueur`, `Status`, `Connected`, `NbrCollision`, `IPAddr`, `Collisions`) VALUES
(4, 10.00, 4, 'Cle', 1, 1, 2, '192.168.0.29', '[{\"x\":5.727364888383949,\"y\":48.965494516369,\"index\":0},{\"x\":8.637572515771415,\"y\":51.1822475787402,\"index\":1}]'),
(52, 1.50, 3, 'PhA', 1, 1, 0, '192.168.0.26', '');

-- --------------------------------------------------------

--
-- Table structure for table `Config`
--

CREATE TABLE `Config` (
  `Id` int(11) NOT NULL,
  `Options` tinyint(1) NOT NULL DEFAULT 0 COMMENT '0=OptionsA, 1=Options B',
  `PtsRecolte` int(11) NOT NULL DEFAULT 10,
  `NbrTOM` int(11) NOT NULL DEFAULT 5,
  `MalusCollision` varchar(45) NOT NULL,
  `NbrBOM_V` int(11) NOT NULL DEFAULT 5,
  `NbrBOM_J` int(11) NOT NULL DEFAULT 5,
  `NbrBOM_N` int(11) NOT NULL DEFAULT 5,
  `NbrBOM_B` int(11) NOT NULL DEFAULT 5,
  `Temps_restant` int(11) NOT NULL,
  `duree` int(11) NOT NULL DEFAULT 180,
  `Status` int(11) NOT NULL DEFAULT 0,
  `Heure_depart` datetime NOT NULL
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_general_ci;

--
-- Dumping data for table `Config`
--

INSERT INTO `Config` (`Id`, `Options`, `PtsRecolte`, `NbrTOM`, `MalusCollision`, `NbrBOM_V`, `NbrBOM_J`, `NbrBOM_N`, `NbrBOM_B`, `Temps_restant`, `duree`, `Status`, `Heure_depart`) VALUES
(1, 0, 10, 5, '0.4', 0, 0, 1, 1, 0, 180, 3, '0000-00-00 00:00:00');

-- --------------------------------------------------------

--
-- Table structure for table `TOM`
--

CREATE TABLE `TOM` (
  `ID` int(11) NOT NULL,
  `Stockage` tinyint(4) NOT NULL,
  `Couleur` tinyint(4) NOT NULL,
  `Connected` tinyint(4) NOT NULL,
  `IPAddr` varchar(20) NOT NULL
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_unicode_520_ci;

--
-- Dumping data for table `TOM`
--

INSERT INTO `TOM` (`ID`, `Stockage`, `Couleur`, `Connected`, `IPAddr`) VALUES
(1, 1, 4, 1, '192.168.0.48'),
(2, 1, 3, 1, '192.168.0.31');

--
-- Indexes for dumped tables
--

--
-- Indexes for table `BOM`
--
ALTER TABLE `BOM`
  ADD PRIMARY KEY (`ID`);

--
-- Indexes for table `Config`
--
ALTER TABLE `Config`
  ADD PRIMARY KEY (`Id`);

--
-- Indexes for table `TOM`
--
ALTER TABLE `TOM`
  ADD PRIMARY KEY (`ID`);

--
-- AUTO_INCREMENT for dumped tables
--

--
-- AUTO_INCREMENT for table `BOM`
--
ALTER TABLE `BOM`
  MODIFY `ID` int(11) NOT NULL AUTO_INCREMENT, AUTO_INCREMENT=53;

--
-- AUTO_INCREMENT for table `TOM`
--
ALTER TABLE `TOM`
  MODIFY `ID` int(11) NOT NULL AUTO_INCREMENT, AUTO_INCREMENT=3;
COMMIT;

/*!40101 SET CHARACTER_SET_CLIENT=@OLD_CHARACTER_SET_CLIENT */;
/*!40101 SET CHARACTER_SET_RESULTS=@OLD_CHARACTER_SET_RESULTS */;
/*!40101 SET COLLATION_CONNECTION=@OLD_COLLATION_CONNECTION */;
