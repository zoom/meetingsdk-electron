const path = require('path')
const webpack = require('webpack')
const { sdkPath, isProduction, enableProductionSourceMap, nodeEnv, makeNativeNodeLoaderOptions } = require('./webpack.shared')

module.exports = {
  mode: isProduction ? 'production' : 'development',
  entry: {
    preload: './src/preload.ts',
    rawdataPreload: './src/rawdataPreload.ts'
  },
  target: 'electron-preload',
  output: {
    path: path.resolve(__dirname, 'dist_electron/main'),
    filename: '[name].js',
    hashFunction: 'sha256',
    clean: false
  },
  resolve: {
    extensions: ['.ts', '.js', '.json'],
    alias: {
      '@nativeSdk': path.resolve(__dirname, sdkPath)
    }
  },
  module: {
    rules: [
      {
        test: /\.ts$/,
        loader: 'ts-loader',
        options: {
          transpileOnly: true,
          ignoreDiagnostics: [7016]
        },
        exclude: /node_modules/
      },
      {
        test: /\.node$/,
        loader: 'native-ext-loader',
        options: makeNativeNodeLoaderOptions('../../../app/')
      }
    ]
  },
  plugins: [
    new webpack.DefinePlugin({
      'process.env.NODE_ENV': JSON.stringify(nodeEnv)
    })
  ],
  node: {
    __dirname: false,
    __filename: false
  },
  devtool: isProduction ? (enableProductionSourceMap ? 'inline-source-map' : undefined) : 'source-map'
}
