#pragma once
#include<string>
#include<any>
#include <memory>
#include <map>
#include <stdexcept>
namespace umaSCE_main::umaSCE_setting
{
	class umaSCE_SettingItem
	{
	public:
		virtual ~umaSCE_SettingItem() = default;

		//获取唯一键
		virtual const std::string& getKey() const = 0;
		//获取值
		virtual std::any getValue() const = 0;
		//设置值
		virtual void setValue(const std::any& value) = 0;
	};
	class umaSCE_SettingManager
	{
	private:
		std::map<std::string, std::unique_ptr<umaSCE_SettingItem>> settings;
	public:
		//增加设置项
		void addSetting(std::unique_ptr<umaSCE_SettingItem> item) { settings[item->getKey()] = std::move(item); }
		//获取设置项的值
		template<typename T>
		T getSetting(const std::string& key) const
		{
			auto it = settings.find(key);
			if (it != settings.end()) 
			{
				return std::any_cast<T>(it->second->getValue());
			}
		}
		//设置设置项的值
		template<typename T>
		void setSetting(const std::string& key, const T& value)
		{
			auto it = settings.find(key);
			if (it != settings.end()) 
			{
				it->second->setValue(value);
			}
		}
		//二元转化
		void toggleSetting(const std::string& key) {
			auto it = settings.find(key);
			if (it != settings.end()) {
				try {
					// 尝试获取当前值并转换为 bool
					bool currentValue = std::any_cast<bool>(it->second->getValue());
					// 取反后设置回去
					it->second->setValue(!currentValue);
				}
				catch (const std::bad_any_cast& e) {
					// 如果设置项不是 bool 类型，则抛出异常
					throw std::runtime_error("Attempted to toggle a non-boolean setting: " + key);
				}
			}
			else {
				// 如果找不到设置项，则抛出异常
				throw std::runtime_error("Setting not found: " + key);
			}
		}
	};

	class umaSCE_SettingBool : public umaSCE_SettingItem
	{
	private:
		std::string key;
		bool value;
	public:
		explicit umaSCE_SettingBool(const std::string& k, bool v) :key(k), value(v) {};
		const std::string& getKey() const override { return key; };
		std::any getValue() const override { return value; };
		void setValue(const std::any& v) override
		{
			try
			{
				value = std::any_cast<bool>((v));
			}
			catch (const std::bad_any_cast& e)
			{
				return;
			}
		}
	};
	class umaSCE_SettingUnshort : public umaSCE_SettingItem
	{
	private:
		std::string key;
		unsigned short value;
	public:
		explicit umaSCE_SettingUnshort(const std::string& k, unsigned short v) :key(k), value(v) {};
		const std::string& getKey() const override { return key; };
		std::any getValue() const override { return value; };
		void setValue(const std::any& v) override
		{
			try
			{
				value = std::any_cast<unsigned short>((v));
			}
			catch (const std::bad_any_cast& e)
			{
				return;
			}
		}
	};
	class umaSCE_SettingWstring : public umaSCE_SettingItem
	{
	private:
		std::string key;
		std::wstring value;
	public:
		explicit umaSCE_SettingWstring(const std::string& k, std::wstring v) :key(k), value(v) {};
		const std::string& getKey() const override { return key; };
		std::any getValue() const override { return value; };
		void setValue(const std::any& v) override
		{
			try
			{
				value = std::any_cast<std::wstring>((v));
			}
			catch (const std::bad_any_cast& e)
			{
				return;
			}
		}
	};
	class umaSCE_SettingString : public umaSCE_SettingItem
	{
	private:
		std::string key;
		std::string value;
	public:
		explicit umaSCE_SettingString(const std::string& k, std::string v) :key(k), value(v) {};
		const std::string& getKey() const override { return key; };
		std::any getValue() const override { return value; };
		void setValue(const std::any& v) override
		{
			try
			{
				value = std::any_cast<std::string>((v));
			}
			catch (const std::bad_any_cast& e)
			{
				return;
			}
		}
	};
}