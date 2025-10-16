-- phpMyAdmin SQL Dump
-- version 4.6.6deb5
-- https://www.phpmyadmin.net/
--
-- Client :  localhost:3306
-- Généré le :  Lun 03 Mars 2025 à 08:48
-- Version du serveur :  10.3.39-MariaDB-0+deb10u2
-- Version de PHP :  7.3.31-1~deb10u7

SET SQL_MODE = "NO_AUTO_VALUE_ON_ZERO";
SET time_zone = "+00:00";


/*!40101 SET @OLD_CHARACTER_SET_CLIENT=@@CHARACTER_SET_CLIENT */;
/*!40101 SET @OLD_CHARACTER_SET_RESULTS=@@CHARACTER_SET_RESULTS */;
/*!40101 SET @OLD_COLLATION_CONNECTION=@@COLLATION_CONNECTION */;
/*!40101 SET NAMES utf8mb4 */;

--
-- Base de données :  `ESTOM`
--

-- --------------------------------------------------------

--
-- Structure de la table `BOM`
--

CREATE TABLE `BOM` (
  `ID` int(11) NOT NULL,
  `Progression` decimal(5,2) NOT NULL,
  `Couleur` tinyint(4) NOT NULL,
  `Status` tinyint(4) NOT NULL,
  `Connected` tinyint(4) NOT NULL,
  `NbrCollision` tinyint(4) NOT NULL,
  `IPAddr` varchar(20) NOT NULL
) ;

--
-- Contenu de la table `BOM`
--

INSERT INTO `BOM` (`ID`, `Progression`, `Couleur`, `Status`, `Connected`, `NbrCollision`, `IPAddr`) VALUES
(4, '0.00', 4, 1, 1, 0, '192.168.0.29'),
(52, '0.00', 3, 1, 0, 0, '192.168.0.26');

-- --------------------------------------------------------

--
-- Structure de la table `Config`
--

CREATE TABLE `Config` (
  `Id` int(11) NOT NULL,
  `Options` tinyint(1) NOT NULL DEFAULT 0 COMMENT '0=OptionsA, 1=Options B',
  `PtsRecolte` int(11) NOT NULL DEFAULT 10,
  `NbrTOM` int(11) NOT NULL DEFAULT 5,
  `NbrBOM` int(11) NOT NULL DEFAULT 5,
  `duree` int(11) NOT NULL DEFAULT 180,
  `Status` int(11) NOT NULL DEFAULT 0
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_general_ci;

--
-- Contenu de la table `Config`
--

INSERT INTO `Config` (`Id`, `Options`, `PtsRecolte`, `NbrTOM`, `NbrBOM`, `duree`, `Status`) VALUES
(1, 0, 10, 10, 4, 60, 0);

-- --------------------------------------------------------

--
-- Structure de la table `Joueurs`
--

CREATE TABLE `Joueurs` (
  `ID` int(11) NOT NULL,
  `Chrono` time NOT NULL,
  `Progression` decimal(5,2) NOT NULL,
  `Collision` tinyint(4) NOT NULL,
  `Couleur` tinyint(4) NOT NULL
) ;

-- --------------------------------------------------------

--
-- Structure de la table `Timer`
--

CREATE TABLE `Timer` (
  `id` int(11) NOT NULL,
  `duree` int(11) NOT NULL DEFAULT 180
) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4 COLLATE=utf8mb4_general_ci;

--
-- Contenu de la table `Timer`
--

INSERT INTO `Timer` (`id`, `duree`) VALUES
(1, 170);

-- --------------------------------------------------------

--
-- Structure de la table `TOM`
--

CREATE TABLE `TOM` (
  `ID` int(11) NOT NULL,
  `Stockage` tinyint(4) NOT NULL,
  `Couleur` tinyint(4) NOT NULL,
  `Connected` tinyint(4) NOT NULL,
  `IPAddr` varchar(20) NOT NULL
) ;

--
-- Contenu de la table `TOM`
--

INSERT INTO `TOM` (`ID`, `Stockage`, `Couleur`, `Connected`, `IPAddr`) VALUES
(1, 1, 4, 1, '192.168.0.48');

--
-- Index pour les tables exportées
--

--
-- Index pour la table `Config`
--
ALTER TABLE `Config`
  ADD PRIMARY KEY (`Id`);

--
-- Index pour la table `Timer`
--
ALTER TABLE `Timer`
  ADD PRIMARY KEY (`id`);

--
-- AUTO_INCREMENT pour les tables exportées
--

--
-- AUTO_INCREMENT pour la table `BOM`
--
ALTER TABLE `BOM`
  MODIFY `ID` int(11) NOT NULL AUTO_INCREMENT;
--
-- AUTO_INCREMENT pour la table `Config`
--
ALTER TABLE `Config`
  MODIFY `Id` int(11) NOT NULL AUTO_INCREMENT, AUTO_INCREMENT=2;
--
-- AUTO_INCREMENT pour la table `Joueurs`
--
ALTER TABLE `Joueurs`
  MODIFY `ID` int(11) NOT NULL AUTO_INCREMENT;
--
-- AUTO_INCREMENT pour la table `Timer`
--
ALTER TABLE `Timer`
  MODIFY `id` int(11) NOT NULL AUTO_INCREMENT, AUTO_INCREMENT=2;
--
-- AUTO_INCREMENT pour la table `TOM`
--
ALTER TABLE `TOM`
  MODIFY `ID` int(11) NOT NULL AUTO_INCREMENT;
/*!40101 SET CHARACTER_SET_CLIENT=@OLD_CHARACTER_SET_CLIENT */;
/*!40101 SET CHARACTER_SET_RESULTS=@OLD_CHARACTER_SET_RESULTS */;
/*!40101 SET COLLATION_CONNECTION=@OLD_COLLATION_CONNECTION */;
